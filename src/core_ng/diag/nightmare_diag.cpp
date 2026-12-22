// O2EM-NG NG diagnostic harness.
//
// Originally written for the VP53 Nightmare investigation; extended in Etapp 3O
// for the Puzzle Piece Panic NG-core investigation.
//
// Opt-in only: returns false unless O2EM_NG_DIAG is set. It runs the NG machine
// headlessly for a bounded number of frames, injects scripted keyboard/joystick
// input, writes per-frame machine state, an opt-in VDC write trace, an opt-in
// bus access trace and optional PGM/PPM dumps.
//
// Diagnostic-only. The observer reads device state and never writes registers.
// With O2EM_NG_DIAG_INSTRUMENT=0 the observer and the bus traces are disabled;
// the per-frame CSV then contains only frame/hash/region so the emulation can be
// compared A/B against an instrumented run.

#include "nightmare_diag.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#include "../audio/audio_device.h"
#include "../diagnostics/bus_trace.h"
#include "../input/adapter.h"
#include "../machine.h"
#include "../memory/cartridge.h"
#include "../video/vdc.h"

namespace o2em::ng {
namespace {

struct KeyEvent {
    int start = 0;
    int duration = 0;
    int key = 0;
};

struct StickEvent {
    int start = 0;
    int duration = 0;
    int bits = 0;
};

std::uint32_t HashBytes(const std::uint8_t* data, std::size_t count) {
    std::uint32_t h = 2166136261u;
    for (std::size_t i = 0; i < count; ++i) {
        h ^= data[i];
        h *= 16777619u;
    }
    return h;
}

std::vector<int> ParseFrameList(const char* text) {
    std::vector<int> out;
    if (!text) return out;
    const char* p = text;
    while (*p) {
        char* end = nullptr;
        const long v = std::strtol(p, &end, 10);
        if (end == p) break;
        out.push_back(static_cast<int>(v));
        p = end;
        while (*p == ',' || *p == ' ') ++p;
    }
    return out;
}

std::vector<KeyEvent> ParseKeySeq(const char* text) {
    std::vector<KeyEvent> out;
    if (!text) return out;
    std::string s(text);
    std::size_t pos = 0;
    while (pos < s.size()) {
        const std::size_t comma = s.find(',', pos);
        const std::string item = s.substr(pos, comma == std::string::npos ? std::string::npos : comma - pos);
        unsigned start = 0, duration = 0;
        int key = -1;
        if (std::sscanf(item.c_str(), "%u:%d:%u", &start, &key, &duration) == 3 && key > 0 && duration > 0) {
            out.push_back({static_cast<int>(start), static_cast<int>(duration), key});
        }
        if (comma == std::string::npos) break;
        pos = comma + 1;
    }
    return out;
}

std::vector<StickEvent> ParseStickSeq(const char* text) {
    std::vector<StickEvent> out;
    if (!text) return out;
    std::string s(text);
    std::size_t pos = 0;
    while (pos < s.size()) {
        const std::size_t comma = s.find(',', pos);
        const std::string item = s.substr(pos, comma == std::string::npos ? std::string::npos : comma - pos);
        unsigned start = 0, duration = 0;
        int bits = 0;
        if (std::sscanf(item.c_str(), "%u:%u:%d", &start, &duration, &bits) == 3 && duration > 0) {
            out.push_back({static_cast<int>(start), static_cast<int>(duration), bits});
        }
        if (comma == std::string::npos) break;
        pos = comma + 1;
    }
    return out;
}

void WritePgm(const char* path, const Framebuffer& fb) {
    std::FILE* f = std::fopen(path, "wb");
    if (!f) return;
    std::fprintf(f, "P5\n%d %d\n255\n", fb.stride, fb.height);
    std::fwrite(fb.pixels.data(), 1, static_cast<std::size_t>(fb.stride) * fb.height, f);
    std::fclose(f);
}

// Generic 16-colour visualisation palette (index -> grey/colour). Used only to
// make the dump viewable; exact O2EM palette values are not needed for the
// comparison.
void WritePpm(const char* path, const Framebuffer& fb) {
    static const std::uint8_t colours[16][3] = {
        {0, 0, 0}, {0, 0, 180}, {0, 160, 0}, {0, 170, 170},
        {180, 0, 0}, {180, 0, 180}, {170, 110, 0}, {200, 200, 200},
        {80, 80, 80}, {80, 80, 255}, {80, 255, 80}, {80, 255, 255},
        {255, 80, 80}, {255, 80, 255}, {255, 255, 80}, {255, 255, 255}};
    std::FILE* f = std::fopen(path, "wb");
    if (!f) return;
    std::fprintf(f, "P6\n%d %d\n255\n", fb.width, fb.height);
    for (int y = 0; y < fb.height; ++y) {
        const std::uint8_t* row = fb.pixels.data() + static_cast<std::size_t>(y) * fb.stride;
        for (int x = 0; x < fb.width; ++x) {
            const std::uint8_t* c = colours[row[x] & 0x0F];
            std::fwrite(c, 1, 3, f);
        }
    }
    std::fclose(f);
}

// VDC write trace sink context. The sink is installed only in instrumented
// runs; it does not mutate any device state.
std::FILE* g_vdcTraceFile = nullptr;
int g_vdcTraceFrame = 0;

void VdcWriteSink(const VdcWriteDiag& e, void*) {
    if (!g_vdcTraceFile) return;
    // Focus set requested by Etapp 3O: objects, control, colour, sound.
    if (!(e.offset <= 0x7F || e.offset == 0xA0 || e.offset == 0xA3 || e.offset == 0xAA))
        return;
    std::fprintf(g_vdcTraceFile,
                 "%d,%lld,%d,%d,%03X,%02X,%02X,%02X,%02X,%02X,%02X,%02X,%d,%d,%d,%d\n",
                 g_vdcTraceFrame, static_cast<long long>(e.tick), e.line, e.hpos,
                 static_cast<unsigned>(e.pc),
                 static_cast<unsigned>(e.raw), static_cast<unsigned>(e.offset),
                 static_cast<unsigned>(e.data_written),
                 static_cast<unsigned>(e.value), static_cast<unsigned>(e.old_value),
                 static_cast<unsigned>(e.control_before),
                 static_cast<unsigned>(e.control_after),
                 e.display ? 1 : 0, e.grid ? 1 : 0, e.accepted ? 1 : 0,
                 e.changed ? 1 : 0);
}

class DiagHost final : public MachineHost {
public:
    std::string out_dir;
    std::vector<int> dump_frames;
    int current_frame = 0;
    std::uint64_t audio_samples = 0;
    std::uint32_t audio_hash = 2166136261u;

    void PresentFrame(const Framebuffer& fb) override {
        for (int f : dump_frames) {
            if (f == current_frame && !out_dir.empty()) {
                char name[512];
                std::snprintf(name, sizeof(name), "%s/frame_%d.pgm", out_dir.c_str(), current_frame);
                WritePgm(name, fb);
                std::snprintf(name, sizeof(name), "%s/frame_%d.ppm", out_dir.c_str(), current_frame);
                WritePpm(name, fb);
            }
        }
    }

    void PushAudio(const std::int16_t* samples, std::size_t count) override {
        if (!samples) return;
        for (std::size_t i = 0; i < count; ++i) {
            const std::uint16_t v = static_cast<std::uint16_t>(samples[i]);
            audio_hash ^= static_cast<std::uint8_t>(v & 0xFF);
            audio_hash *= 16777619u;
            audio_hash ^= static_cast<std::uint8_t>((v >> 8) & 0xFF);
            audio_hash *= 16777619u;
        }
        audio_samples += count;
    }

    void OnFrameComplete(std::uint64_t) override {}

    void ResetAudioStats() {
        audio_samples = 0;
        audio_hash = 2166136261u;
    }
};

int EnvInt(const char* name, int fallback) {
    if (const char* v = std::getenv(name)) {
        char* end = nullptr;
        const long n = std::strtol(v, &end, 10);
        if (end != v) return static_cast<int>(n);
    }
    return fallback;
}

bool EnvFlag(const char* name, bool fallback) {
    if (const char* v = std::getenv(name)) {
        if (!*v) return fallback;
        return !(*v == '0');
    }
    return fallback;
}

const char* RegionName(Region region) {
    switch (region) {
    case Region::Ntsc: return "NTSC";
    case Region::Pal: return "PAL";
    case Region::Auto:
    default: return "AUTO";
    }
}

bool DetectVpp(const char* biosPath, std::uint32_t& crcOut) {
    std::uint8_t bytes[1024] = {};
    std::size_t got = 0;
    if (std::FILE* f = std::fopen(biosPath, "rb")) {
        got = std::fread(bytes, 1, sizeof(bytes), f);
        std::fclose(f);
    }
    crcOut = (got == sizeof(bytes)) ? Crc32(bytes, got) : 0u;
    return got == sizeof(bytes) &&
           (crcOut == 0xE20A9F41u || crcOut == 0x11647CA5u);
}

void WriteBusRecords(std::FILE* f, const std::vector<BusRecord>& records) {
    for (const BusRecord& r : records) {
        std::fprintf(f, "%lld,%llu,%03X,%s,%02X,%02X,%02X,%02X,%02X,%s\n",
                     static_cast<long long>(r.tick),
                     static_cast<unsigned long long>(r.cpu_cycle),
                     static_cast<unsigned>(r.pc),
                     BusOpName(r.op),
                     static_cast<unsigned>(r.address),
                     static_cast<unsigned>(r.data),
                     static_cast<unsigned>(r.p1),
                     static_cast<unsigned>(r.p2),
                     static_cast<unsigned>(r.bank),
                     BusDeviceName(r.device));
    }
}

} // namespace

bool RunNgNightmareDiagIfRequested(int& result) {
    const char* dir = std::getenv("O2EM_NG_DIAG");
    if (!dir || !*dir) return false;

    result = 2;
    const char* rom = std::getenv("O2EM_NG_DIAG_ROM");
    const char* bios = std::getenv("O2EM_NG_DIAG_BIOS");
    if (!rom || !*rom || !bios || !*bios) {
        std::fprintf(stderr, "  O2EM_NG_DIAG needs O2EM_NG_DIAG_ROM and O2EM_NG_DIAG_BIOS\n");
        return true;
    }

    const bool instrument = EnvFlag("O2EM_NG_DIAG_INSTRUMENT", true);

    // Region: explicit pal/ntsc. Default PAL preserves the pre-3O behaviour.
    Region region = Region::Pal;
    if (const char* v = std::getenv("O2EM_NG_DIAG_REGION")) {
        if (std::strcmp(v, "ntsc") == 0)
            region = Region::Ntsc;
        else if (std::strcmp(v, "pal") == 0)
            region = Region::Pal;
        else if (*v) {
            std::fprintf(stderr, "  O2EM_NG_DIAG_REGION must be ntsc or pal\n");
            return true;
        }
    }

    int frames_requested = 600;
    if (const char* v = std::getenv("O2EM_NG_DIAG_FRAMES")) {
        const int n = std::atoi(v);
        if (n > 0 && n <= 20000) frames_requested = n;
    }

    const int cpu_window = EnvInt("O2EM_NG_DIAG_CPU_WINDOW", -1);

    const std::vector<KeyEvent> keys = ParseKeySeq(std::getenv("O2EM_NG_DIAG_KEYS"));
    const std::vector<StickEvent> sticks = ParseStickSeq(std::getenv("O2EM_NG_DIAG_STICKS"));
    const std::vector<int> dumps = ParseFrameList(std::getenv("O2EM_NG_DIAG_DUMP_FRAMES"));

    std::uint32_t bios_crc = 0;
    const bool vpp = DetectVpp(bios, bios_crc);

    MachineConfig config;
    config.bios_path = bios;
    config.cartridge_path = rom;
    config.region = region;
    config.vpp_enabled = vpp;
    config.g7400 = vpp;
    config.voice_enabled = EnvFlag("O2EM_NG_DIAG_VOICE", false);

    std::error_code ec;
    std::filesystem::create_directories(dir, ec);

    DiagHost host;
    host.out_dir = dir;
    host.dump_frames = dumps;

    std::FILE* framesCsv = std::fopen((std::string(dir) + "/frames.csv").c_str(), "wb");
    std::FILE* vdcCsv = nullptr;
    std::FILE* accessCsv = nullptr;
    std::FILE* cpuCsv = nullptr;

    if (framesCsv) {
        if (instrument) {
            std::fprintf(framesCsv,
                         "frame,hash,region,now,cpu_pc,cpu_cycles,irq_pending,irq_in_service,"
                         "vdc_control,vdc_status,vdc_irq,vblank,hblank,xbeam,ybeam,vdc_a3,"
                         "aa_raw,aa_effective,audio_samples,audio_hash,input_keys,input_fire,input_stick\n");
        } else {
            std::fprintf(framesCsv, "frame,hash,region\n");
        }
    }
    if (instrument) {
        vdcCsv = std::fopen((std::string(dir) + "/vdc_writes.csv").c_str(), "wb");
        if (vdcCsv) {
            std::fprintf(vdcCsv,
                         "frame,tick,line,hpos,pc,raw,offset,data_written,stored,old,"
                         "control_before,control_after,display,grid,accepted,changed\n");
        }
    }
    if (instrument && cpu_window < 0) {
        accessCsv = std::fopen((std::string(dir) + "/bus_access.csv").c_str(), "wb");
        if (accessCsv) {
            std::fprintf(accessCsv,
                         "tick,cpu_cycle,pc,op,address,data,p1,p2,bank,device\n");
        }
    }
    if (instrument && cpu_window >= 0) {
        cpuCsv = std::fopen((std::string(dir) + "/cpu_window.csv").c_str(), "wb");
        if (cpuCsv) {
            std::fprintf(cpuCsv,
                         "tick,cpu_cycle,pc,op,address,data,p1,p2,bank,device\n");
        }
        if (cpu_window + 1 > frames_requested) frames_requested = cpu_window + 1;
    }

    auto machine = Machine::Create(config, host);
    if (!machine) {
        std::fprintf(stderr, "  machine create failed\n");
        if (framesCsv) std::fclose(framesCsv);
        if (vdcCsv) std::fclose(vdcCsv);
        if (accessCsv) std::fclose(accessCsv);
        if (cpuCsv) std::fclose(cpuCsv);
        return true;
    }
    if (!machine->Load()) {
        std::fprintf(stderr, "  machine load failed (ROM/BIOS)\n");
        if (framesCsv) std::fclose(framesCsv);
        if (vdcCsv) std::fclose(vdcCsv);
        if (accessCsv) std::fclose(accessCsv);
        if (cpuCsv) std::fclose(cpuCsv);
        return true;
    }
    g_vdcTraceFile = vdcCsv;
    g_vdcTraceFrame = 0;
    SetVdcWriteDiagSink(instrument ? VdcWriteSink : nullptr, nullptr);

    machine->PowerOn();

    BusTrace& trace = machine->MutableTrace();
    if (instrument && cpu_window < 0) {        BusTraceFilter filter{};
        filter.from_tick = 0;
        filter.to_tick = INT64_MAX;
        filter.pc_min = 0x0000;
        filter.pc_max = 0x0FFF;
        filter.op_mask = 0xFFFF;
        filter.max_records = 2000000;
        filter.include_program_fetch = false;
        trace.SetFilter(filter);
        trace.SetEnabled(true);
    }

    bool pressed[kO2emKeyMax + 1] = {};
    for (int frame = 0; frame < frames_requested; ++frame) {
        for (int k = 0; k <= kO2emKeyMax; ++k) pressed[k] = false;
        for (const auto& e : keys) {
            if (frame >= e.start && frame < e.start + e.duration) {
                if (e.key >= 1 && e.key <= kO2emKeyMax) pressed[e.key] = true;
            }
        }

        ControllerState p1;
        ControllerState p2;
        for (const auto& e : sticks) {
            if (frame >= e.start && frame < e.start + e.duration) {
                const std::uint8_t bits = static_cast<std::uint8_t>(e.bits & 0xFF);
                p1.up = (bits & 0x01) != 0;
                p1.right = (bits & 0x02) != 0;
                p1.down = (bits & 0x04) != 0;
                p1.left = (bits & 0x08) != 0;
                p1.fire = (bits & 0x10) != 0;
                p2 = p1;
            }
        }

        MachineInput mi = BuildMachineInput(pressed, kO2emKeyMax + 1, p1, p2, false);
        machine->SetMachineInput(mi);

        g_vdcTraceFrame = frame;
        host.current_frame = frame;
        host.ResetAudioStats();

        // One-frame instruction/bus window: enable the fetch trace only for the
        // exact frame requested, then disable it. This never touches machine
        // state; it only changes which bus records are retained.
        if (instrument && cpu_window >= 0 && frame == cpu_window) {
            BusTraceFilter filter{};
            filter.from_tick = machine->Now();
            filter.to_tick = filter.from_tick + machine->Profile().FrameTicks();
            filter.pc_min = 0x0000;
            filter.pc_max = 0x0FFF;
            filter.op_mask = 0xFFFF;
            filter.max_records = 500000;
            filter.include_program_fetch = true;
            trace.Reset();
            trace.SetFilter(filter);
            trace.SetEnabled(true);
        }

        machine->RunFrame();

        if (instrument && cpu_window >= 0 && frame == cpu_window) {
            trace.SetEnabled(false);
            if (cpuCsv) WriteBusRecords(cpuCsv, trace.Records());
        }

        const Framebuffer& fb = machine->GetFramebuffer();
        const std::uint32_t hash = HashBytes(fb.pixels.data(), fb.pixels.size());
        const Mcs48State& cs = machine->CpuState();
        const Vdc& vdc = machine->Vdc();
        const std::uint8_t aa_raw = vdc.Registers()[0xAA];
        const std::uint8_t aa_effective = machine->Audio().ReadRegister(0xAA);

        unsigned long long keys_bits = 0;
        for (int k = 1; k <= kO2emKeyMax; ++k)
            if (pressed[k]) keys_bits |= (1ull << k);
        const std::uint8_t stick_bits = ControllerBits(p1);

        if (framesCsv) {
            if (instrument) {
                std::fprintf(framesCsv,
                             "%d,%08X,%s,%lld,%03X,%llu,%d,%d,%02X,%02X,%d,%d,%d,%d,%d,%02X,%02X,%02X,%llu,%08X,%016llX,%d,%02X\n",
                             frame, hash, RegionName(region),
                             static_cast<long long>(machine->Now()),
                             static_cast<unsigned>(cs.pc),
                             static_cast<unsigned long long>(cs.cycles),
                             cs.irq_pending ? 1 : 0,
                             cs.irq_in_service ? 1 : 0,
                             static_cast<unsigned>(vdc.Control()),
                             static_cast<unsigned>(vdc.Status()),
                             vdc.IrqLine() ? 1 : 0,
                             vdc.Vblank() ? 1 : 0,
                             vdc.Hblank() ? 1 : 0,
                             vdc.XBeam(machine->Now()),
                             vdc.YBeam(machine->Now()),
                             static_cast<unsigned>(vdc.Registers()[0xA3]),
                             static_cast<unsigned>(aa_raw),
                             static_cast<unsigned>(aa_effective),
                             static_cast<unsigned long long>(host.audio_samples),
                             static_cast<unsigned>(host.audio_hash),
                             keys_bits,
                             p1.fire ? 1 : 0,
                             static_cast<unsigned>(stick_bits));
            } else {
                std::fprintf(framesCsv, "%d,%08X,%s\n", frame, hash, RegionName(region));
            }
        }
    }

    trace.SetEnabled(false);
    SetVdcWriteDiagSink(nullptr, nullptr);
    g_vdcTraceFile = nullptr;

    if (accessCsv) {
        WriteBusRecords(accessCsv, trace.Records());
        std::fprintf(accessCsv, "# truncated=%d records=%zu\n",
                     trace.Truncated() ? 1 : 0, trace.Size());
    }

    if (framesCsv) std::fclose(framesCsv);
    if (vdcCsv) std::fclose(vdcCsv);
    if (accessCsv) std::fclose(accessCsv);
    if (cpuCsv) std::fclose(cpuCsv);

    const MachineInfo info = machine->GetInfo();
    std::printf("O2EM-NG NG diag: rom=%s crc=%08X bios=%s crc=%08X region=%s vpp=%d frames=%d instrument=%d\n",
                rom, info.cartridge_crc, bios, bios_crc,
                RegionName(info.active_region), vpp ? 1 : 0, frames_requested,
                instrument ? 1 : 0);
    if (instrument)
        std::printf("  bus records=%zu truncated=%d cpu_window=%d\n",
                    trace.Size(), trace.Truncated() ? 1 : 0, cpu_window);
    result = frames_requested > 0 ? 0 : 2;
    return true;
}

} // namespace o2em::ng
