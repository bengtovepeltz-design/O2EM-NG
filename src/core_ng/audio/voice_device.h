#pragma once
// O2EM-NG The Voice device (WAV-based).
//
// Behaviour reference: original O2EM voice.c / vmachine.cpp ext_write:
//   bank 0 = 0xE4, banks 1..8 = 0xE8..0xEF
//   sample addresses 0x80..0xFF
//   MOVX data bit 5 = 0 -> reset, 1 -> bank select or trigger
//   CPU-visible busy is exposed as T0 (JT0/JNT0).
//
// The SP0256 has a one-deep command buffer. While a sample is playing, one
// further command may be pending; LRQ/T0 stays busy until that pending
// command starts. A triggered sample always plays to completion and is not
// replaced by a later command.
//
// The device is deliberately independent of SDL, the frontend and the legacy
// O2EM globals. It produces mono 48 kHz PCM that the NG machine mixes with
// the existing i824x sound output.

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

#include "../state.h"
#include "../timebase.h"

namespace o2em::ng {

class VoiceDevice {
public:
    void Configure(const HardwareProfile& profile, int sample_rate = 48000);

    // Loads all present WAV files from the supplied directory. Missing files
    // are normal: only the populated bank/address slots become valid.
    std::size_t LoadSamples(const std::filesystem::path& directory,
                            int target_rate = 48000);

    void SetEnabled(bool enabled) { enabled_ = enabled; }
    bool Enabled() const { return enabled_; }
    std::size_t LoadedSamples() const { return loaded_samples_; }
    bool SamplesLoaded() const { return samples_loaded_; }
    const std::string& LastError() const { return last_error_; }

    void SetVolume(int volume);
    int Volume() const { return volume_; }

    void PowerOn(Tick now = 0);
    void Reset(Tick now);
    void Mute();

    // Called from MachineBus only for the original Voice write window.
    // The pc parameter is diagnostic-only and does not affect behaviour.
    void WriteCommand(std::uint8_t address, std::uint8_t data, Tick tick,
                      std::uint8_t p1 = 0xFF, std::uint16_t pc = 0xFFFF);

    // T0/LRQ equivalent: true while the short ALD start pulse is active or a
    // pending command is waiting for the active sample to finish.
    bool Busy() const { return busy_; }

    // Advances playback state and produces PCM up to the authoritative tick.
    void AdvanceTo(Tick tick);
    void Drain(std::vector<std::int16_t>& out);

private:
    struct Sample {
        std::vector<std::int16_t> pcm48;
        std::string name;
        bool valid = false;
    };

    void Trigger(std::uint8_t address, Tick tick);
    void StartSample(std::uint8_t address, int bank, Tick tick,
                     bool start_pulse);
    void FinishActive(Tick tick);
    void StopPlayback(bool clear_pcm);
    void EmitSample();
    static bool TraceEnabled();

    HardwareProfile profile_{};
    int sample_rate_ = 48000;
    std::int64_t tick_hz_num_ = 1;
    std::int64_t tick_hz_den_ = 1;
    std::int64_t tick_step_ = 1;

    std::array<std::array<Sample, 128>, 9> samples_{};
    std::size_t loaded_samples_ = 0;
    bool samples_loaded_ = false;
    bool enabled_ = false;

    int bank_ = 0;
    int address_ = 0;
    int playing_bank_ = 0;
    int volume_ = 100;

    bool playing_ = false;
    bool busy_ = false;
    // SP0256 has a single pending command slot. LRQ/T0 stays busy while a
    // command is waiting for the active sample to finish.
    bool pending_ = false;
    int pending_bank_ = 0;
    std::uint8_t pending_address_ = 0;
    Tick pending_tick_ = 0;
    Tick last_tick_ = 0;
    Tick busy_until_ = 0;
    Tick end_tick_ = 0;
    Tick start_tick_ = 0;
    std::size_t position_ = 0;
    std::int64_t sample_phase_ = 0;

    std::vector<std::int16_t> pcm_;
    std::string last_error_;
};

} // namespace o2em::ng
