#include "voice_device.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string_view>

namespace o2em::ng {

namespace {

std::uint16_t ReadU16(const std::vector<std::uint8_t>& bytes, std::size_t offset) {
    if (offset + 2 > bytes.size()) return 0;
    return static_cast<std::uint16_t>(bytes[offset]) |
           static_cast<std::uint16_t>(bytes[offset + 1] << 8);
}

std::uint32_t ReadU32(const std::vector<std::uint8_t>& bytes, std::size_t offset) {
    if (offset + 4 > bytes.size()) return 0;
    return static_cast<std::uint32_t>(bytes[offset]) |
           (static_cast<std::uint32_t>(bytes[offset + 1]) << 8) |
           (static_cast<std::uint32_t>(bytes[offset + 2]) << 16) |
           (static_cast<std::uint32_t>(bytes[offset + 3]) << 24);
}

bool TagEquals(const std::vector<std::uint8_t>& bytes, std::size_t offset,
               const char* tag) {
    if (offset + 4 > bytes.size()) return false;
    return std::memcmp(bytes.data() + offset, tag, 4) == 0;
}

std::vector<std::int16_t> ResampleLinear(const std::vector<std::int16_t>& input,
                                         int sourceRate, int targetRate) {
    if (input.empty() || sourceRate <= 0 || targetRate <= 0 ||
        sourceRate == targetRate)
        return input;

    const std::size_t outputCount = static_cast<std::size_t>(
        (static_cast<std::uint64_t>(input.size()) * static_cast<std::uint64_t>(targetRate) +
         static_cast<std::uint64_t>(sourceRate) - 1) /
        static_cast<std::uint64_t>(sourceRate));
    std::vector<std::int16_t> output(outputCount);
    const double step = static_cast<double>(sourceRate) / targetRate;
    for (std::size_t i = 0; i < outputCount; ++i) {
        const double pos = static_cast<double>(i) * step;
        const std::size_t i0 = static_cast<std::size_t>(pos);
        const std::size_t i1 = (i0 + 1 < input.size()) ? i0 + 1 : i0;
        const double fraction = pos - static_cast<double>(i0);
        const double value = static_cast<double>(input[i0]) +
                             (static_cast<double>(input[i1]) -
                              static_cast<double>(input[i0])) * fraction;
        const long rounded = std::lround(value);
        output[i] = static_cast<std::int16_t>(
            std::clamp(rounded, -32768L, 32767L));
    }
    return output;
}

struct WavPcm {
    int rate = 0;
    int channels = 0;
    int bits = 0;
    std::vector<std::int16_t> samples;
};

bool ParseWav(const std::vector<std::uint8_t>& bytes, WavPcm& out,
              std::string& error) {
    if (bytes.size() < 12 || !TagEquals(bytes, 0, "RIFF") ||
        !TagEquals(bytes, 8, "WAVE")) {
        error = "not RIFF/WAVE";
        return false;
    }

    bool haveFormat = false;
    int format = 0;
    std::size_t dataOffset = 0;
    std::size_t dataSize = 0;
    std::size_t pos = 12;
    while (pos + 8 <= bytes.size()) {
        const std::uint32_t chunkSize = ReadU32(bytes, pos + 4);
        const std::size_t payload = pos + 8;
        if (TagEquals(bytes, pos, "fmt ") && chunkSize >= 16 &&
            payload + 16 <= bytes.size()) {
            format = ReadU16(bytes, payload);
            out.channels = ReadU16(bytes, payload + 2);
            out.rate = static_cast<int>(ReadU32(bytes, payload + 4));
            out.bits = ReadU16(bytes, payload + 14);
            haveFormat = true;
        } else if (TagEquals(bytes, pos, "data")) {
            dataOffset = payload;
            dataSize = std::min<std::size_t>(chunkSize,
                bytes.size() - payload);
        }

        const std::uint64_t next = static_cast<std::uint64_t>(payload) +
                                   static_cast<std::uint64_t>(chunkSize) +
                                   (chunkSize & 1u);
        if (next <= pos) break;
        pos = static_cast<std::size_t>(next);
        if (pos > bytes.size()) break;
    }

    if (!haveFormat || dataOffset == 0 || dataSize == 0) {
        error = "missing fmt/data";
        return false;
    }
    if (format != 1) {
        error = "not PCM";
        return false;
    }
    if (out.channels <= 0 || (out.bits != 8 && out.bits != 16)) {
        error = "unsupported PCM";
        return false;
    }

    const std::size_t bytesPerSample = static_cast<std::size_t>(out.bits / 8);
    const std::size_t frameBytes = bytesPerSample *
        static_cast<std::size_t>(out.channels);
    if (frameBytes == 0) {
        error = "invalid frame size";
        return false;
    }
    const std::size_t frames = dataSize / frameBytes;
    if (frames == 0) {
        error = "empty data";
        return false;
    }

    out.samples.reserve(frames);
    for (std::size_t frame = 0; frame < frames; ++frame) {
        const std::size_t offset = dataOffset + frame * frameBytes;
        int32_t mixed = 0;
        for (int channel = 0; channel < out.channels; ++channel) {
            const std::size_t at = offset +
                static_cast<std::size_t>(channel) * bytesPerSample;
            int32_t value = 0;
            if (out.bits == 8) {
                value = (static_cast<int32_t>(bytes[at]) - 128) * 256;
            } else {
                const std::uint16_t raw = static_cast<std::uint16_t>(
                    bytes[at] | (bytes[at + 1] << 8));
                value = static_cast<std::int16_t>(raw);
            }
            mixed += value;
        }
        out.samples.push_back(static_cast<std::int16_t>(
            std::clamp(mixed / out.channels, -32768, 32767)));
    }
    return true;
}

bool ReadFileBytes(const std::filesystem::path& path,
                   std::vector<std::uint8_t>& bytes) {
    std::ifstream file(path, std::ios::binary);
    if (!file) return false;
    bytes.assign(std::istreambuf_iterator<char>(file),
                 std::istreambuf_iterator<char>());
    return !bytes.empty();
}

} // namespace

void VoiceDevice::Configure(const HardwareProfile& profile, int sample_rate) {
    profile_ = profile;
    sample_rate_ = sample_rate > 0 ? sample_rate : 48000;
    tick_hz_num_ = profile_.cpu_hz.num * 12;
    tick_hz_den_ = profile_.cpu_hz.den > 0 ? profile_.cpu_hz.den : 1;
    if (tick_hz_num_ <= 0) tick_hz_num_ = 1;
    tick_step_ = static_cast<std::int64_t>(sample_rate_) * tick_hz_den_;
    if (tick_step_ <= 0) tick_step_ = 1;
    last_tick_ = 0;
}

void VoiceDevice::SetVolume(int volume) {
    volume_ = (std::clamp)(volume, 0, 100);
}

void VoiceDevice::PowerOn(Tick now) {
    Reset(now);
}

void VoiceDevice::Reset(Tick now) {
    StopPlayback(true);
    bank_ = 0;
    address_ = 0;
    playing_bank_ = 0;
    pending_ = false;
    pending_bank_ = 0;
    pending_address_ = 0;
    pending_tick_ = 0;
    last_tick_ = now < 0 ? 0 : now;
    start_tick_ = last_tick_;
    busy_until_ = last_tick_;
    end_tick_ = last_tick_;
}

void VoiceDevice::Mute() {
    StopPlayback(true);
}

void VoiceDevice::StopPlayback(bool clearPcm) {
    playing_ = false;
    busy_ = false;
    position_ = 0;
    sample_phase_ = 0;
    if (clearPcm) {
        pcm_.clear();
        pending_ = false;
    }
}

std::size_t VoiceDevice::LoadSamples(const std::filesystem::path& directory,
                                     int targetRate) {
    if (targetRate > 0)
        sample_rate_ = targetRate;

    for (auto& bank : samples_) {
        for (auto& sample : bank) {
            sample = Sample{};
        }
    }
    loaded_samples_ = 0;
    samples_loaded_ = true;
    last_error_.clear();

    std::error_code error;
    if (directory.empty() || !std::filesystem::is_directory(directory, error) ||
        error) {
        last_error_ = "Voice directory not found: " + directory.string();
        std::printf("The Voice: %s\n", last_error_.c_str());
        std::fflush(stdout);
        return 0;
    }

    std::size_t invalid = 0;
    for (int bankIndex = 0; bankIndex < 9; ++bankIndex) {
        const int bank = bankIndex == 0 ? 0xE4 : 0xE8 + bankIndex - 1;
        for (int sampleIndex = 0; sampleIndex < 128; ++sampleIndex) {
            const int address = 0x80 + sampleIndex;
            char fileName[16]{};
            std::snprintf(fileName, sizeof(fileName), "%02X%02X.WAV",
                          bank, address);
            std::filesystem::path path = directory / fileName;
            if (!std::filesystem::is_regular_file(path, error) || error) {
                error.clear();
                std::string lower = fileName;
                std::transform(lower.begin(), lower.end(), lower.begin(),
                    [](unsigned char c) {
                        return static_cast<char>(std::tolower(c));
                    });
                path = directory / lower;
                if (!std::filesystem::is_regular_file(path, error) || error) {
                    error.clear();
                    continue;
                }
            }

            std::vector<std::uint8_t> bytes;
            if (!ReadFileBytes(path, bytes)) {
                ++invalid;
                continue;
            }
            WavPcm wav;
            std::string parseError;
            if (!ParseWav(bytes, wav, parseError)) {
                ++invalid;
                continue;
            }

            Sample& sample = samples_[bankIndex][sampleIndex];
            sample.name = path.filename().string();
            sample.pcm48 = ResampleLinear(wav.samples, wav.rate, sample_rate_);
            sample.valid = !sample.pcm48.empty();
            if (sample.valid)
                ++loaded_samples_;
            else
                ++invalid;
        }
    }

    if (invalid > 0)
        std::printf("The Voice: %zu sample file(s) skipped\n", invalid);
    std::printf("The Voice: %zu samples loaded from %s\n",
                loaded_samples_, directory.string().c_str());
    std::fflush(stdout);
    return loaded_samples_;
}

bool VoiceDevice::TraceEnabled() {
    static int enabled = -1;
    if (enabled < 0) {
        const char* value = std::getenv("O2EM_VOICE_TRACE");
        enabled = (value && *value && *value != '0') ? 1 : 0;
    }
    return enabled != 0;
}

void VoiceDevice::WriteCommand(std::uint8_t address, std::uint8_t data,
                               Tick tick, std::uint8_t p1, std::uint16_t pc) {
    if (TraceEnabled()) {
        std::printf("VOICE CMD tick=%lld pc=%03X p1=%02X addr=%02X data=%02X bank=%d busy=%d\n",
                    static_cast<long long>(tick), pc, p1, address, data, bank_,
                    busy_ ? 1 : 0);
        std::fflush(stdout);
    }

    if (!enabled_)
        return;

    if (!(data & 0x20)) {
        Reset(tick);
        return;
    }

    if (address == 0xE4) {
        bank_ = 0;
    } else if (address >= 0xE8 && address <= 0xEF) {
        bank_ = address - 0xE7;
    } else if ((address >= 0x80 && address <= 0xDF) ||
               (address >= 0xF0 && address <= 0xFF)) {
        Trigger(address, tick);
    }
}

void VoiceDevice::Trigger(std::uint8_t address, Tick tick) {
    if (busy_) {
        if (TraceEnabled()) {
            std::printf("VOICE DROP addr=%02X busy (bank=%d pending=%d)\n",
                        address, bank_, pending_ ? 1 : 0);
            std::fflush(stdout);
        }
        return;
    }

    if (bank_ < 0 || bank_ > 8) {
        StopPlayback(true);
        return;
    }
    const int index = static_cast<int>(address) - 0x80;
    if (index < 0 || index >= 128) {
        StopPlayback(true);
        return;
    }
    Sample& sample = samples_[bank_][index];
    if (!sample.valid || sample.pcm48.empty()) {
        StopPlayback(true);
        if (TraceEnabled()) {
            std::printf("VOICE MISSING bank=%d addr=%02X\n", bank_, address);
            std::fflush(stdout);
        }
        return;
    }

    if (playing_) {
        // The SP0256 has one pending command slot. LRQ (T0) stays high while
        // the command waits for the active sample to finish. PCM already
        // generated for the active sample is kept.
        pending_ = true;
        pending_bank_ = bank_;
        pending_address_ = address;
        pending_tick_ = tick < 0 ? 0 : tick;
        busy_ = true;
        busy_until_ = end_tick_;
        if (TraceEnabled()) {
            std::printf("VOICE PENDING bank=%d addr=%02X file=%s "
                        "active_bank=%d active_addr=%02X active_end=%lld\n",
                        pending_bank_, pending_address_, sample.name.c_str(),
                        playing_bank_, address_,
                        static_cast<long long>(end_tick_));
            std::fflush(stdout);
        }
        return;
    }

    StartSample(address, bank_, tick, true);
}

void VoiceDevice::StartSample(std::uint8_t address, int bank, Tick tick,
                              bool start_pulse) {
    StopPlayback(false);
    pending_ = false;
    address_ = address;
    playing_bank_ = bank;
    playing_ = true;
    position_ = 0;
    sample_phase_ = 0;
    last_tick_ = tick < 0 ? 0 : tick;
    start_tick_ = last_tick_;

    const Sample& sample =
        samples_[bank][static_cast<std::size_t>(address - 0x80)];
    const std::int64_t sampleTicks =
        (static_cast<std::int64_t>(sample.pcm48.size()) * tick_hz_num_ +
         tick_step_ - 1) / tick_step_;
    end_tick_ = last_tick_ + std::max<std::int64_t>(1, sampleTicks);

    if (start_pulse) {
        // A freshly loaded ALD raises LRQ for roughly 20 CPU cycles. This is
        // the short start pulse, not the full sample duration.
        busy_ = true;
        busy_until_ = std::min<std::int64_t>(
            end_tick_, last_tick_ + 20 * kTicksPerCpuCycle);
        if (busy_until_ <= last_tick_)
            busy_until_ = last_tick_ + 1;
    } else {
        // A pending command starts when the previous sample finishes. LRQ is
        // released immediately; the next command can be loaded on the next
        // CPU poll.
        busy_ = false;
        busy_until_ = last_tick_;
    }

    if (TraceEnabled()) {
        std::printf("VOICE START bank=%d addr=%02X file=%s pcm=%zu "
                    "source=%s busy_until=%lld\n",
                    bank, address, sample.name.c_str(), sample.pcm48.size(),
                    start_pulse ? "direct" : "pending",
                    static_cast<long long>(busy_until_));
        std::fflush(stdout);
    }
}

void VoiceDevice::FinishActive(Tick tick) {
    playing_ = false;
    busy_ = false;

    if (pending_) {
        const int bank = pending_bank_;
        const std::uint8_t address = pending_address_;
        pending_ = false;
        StartSample(address, bank, tick, false);
    }
}

void VoiceDevice::EmitSample() {
    if (!enabled_ || !playing_ || playing_bank_ < 0 || playing_bank_ > 8)
        return;
    const Sample& sample =
        samples_[playing_bank_][static_cast<std::size_t>(address_ - 0x80)];
    if (position_ >= sample.pcm48.size()) {
        if (TraceEnabled()) {
            std::printf("VOICE SAMPLE_END bank=%d addr=%02X pcm=%zu "
                        "reason=data_end\n",
                        playing_bank_, address_, sample.pcm48.size());
            std::fflush(stdout);
        }
        playing_ = false;
        busy_ = false;
        return;
    }
    const std::int32_t scaled =
        (static_cast<std::int32_t>(sample.pcm48[position_]) * volume_) / 100;
    pcm_.push_back(static_cast<std::int16_t>(
        (std::clamp)(scaled, -32768, 32767)));
    ++position_;
}

void VoiceDevice::AdvanceTo(Tick tick) {
    if (tick < 0) tick = 0;
    if (tick <= last_tick_) {
        last_tick_ = tick;
        return;
    }

    const Tick delta = tick - last_tick_;
    if (playing_ && enabled_ && delta > 0) {
        // Never generate past the end of the sample.
        Tick remaining = delta;
        if (tick > end_tick_)
            remaining = std::max<Tick>(0, end_tick_ - last_tick_);
        while (remaining > 0) {
            const std::int64_t until =
                (tick_hz_num_ - sample_phase_ + tick_step_ - 1) / tick_step_;
            const std::int64_t take = std::min<std::int64_t>(
                remaining, until > 0 ? until : 1);
            sample_phase_ += take * tick_step_;
            remaining -= take;
            if (sample_phase_ >= tick_hz_num_) {
                sample_phase_ -= tick_hz_num_;
                EmitSample();
                if (!playing_)
                    break;
            }
        }
    }

    last_tick_ = tick;
    if (busy_ && tick >= busy_until_)
        busy_ = false;

    if (playing_ && tick >= end_tick_) {
        if (TraceEnabled()) {
            const Sample& sample =
                samples_[playing_bank_][static_cast<std::size_t>(address_ - 0x80)];
            std::printf("VOICE SAMPLE_END bank=%d addr=%02X pcm=%zu "
                        "reason=end_tick\n",
                        playing_bank_, address_, sample.pcm48.size());
            std::fflush(stdout);
        }
        FinishActive(tick);
    } else if (!playing_ && pending_) {
        FinishActive(tick);
    }
}

void VoiceDevice::Drain(std::vector<std::int16_t>& out) {
    if (pcm_.empty())
        return;
    if (TraceEnabled()) {
        std::printf("VOICE PCM samples=%zu\n", pcm_.size());
        std::fflush(stdout);
    }
    out.insert(out.end(), pcm_.begin(), pcm_.end());
    pcm_.clear();
}

} // namespace o2em::ng
