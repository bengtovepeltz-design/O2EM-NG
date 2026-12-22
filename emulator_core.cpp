#include "emulator_core.h"
#include "vdc_stub.h"
#include "src/ng_host/sdl_ng_host.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include "types.h"
#include "vmachine.h"
#include "config.h"
#include "crc32.h"
#include "cpu.h"
#include "keyboard.h"
#include <cstdint>
#include "audio.h"
#include "c7010.h"
#include "src/mcs48/g7400_freeze_trace.h"

static long FileSize(FILE* stream)
{
    long current = ftell(stream);
    fseek(stream, 0L, SEEK_END);
    long length = ftell(stream);
    fseek(stream, current, SEEK_SET);
    return length;
}

static bool LoadBios(const std::string& biosPath, unsigned long& biosCrc)
{
    FILE* fn = fopen(biosPath.c_str(), "rb");

    if (!fn)
        return false;

    if (fread(rom_table[0], 1024, 1, fn) != 1)
    {
        fclose(fn);
        return false;
    }

    fclose(fn);

    for (int i = 1; i < 8; i++)
        memcpy(rom_table[i], rom_table[0], 1024);

    biosCrc = crc32_buf(rom_table[0], 1024);

    switch (biosCrc)
    {
    case 0x8016A315:
        app_data.vpp = 0;
        app_data.bios = ROM_O2;
        std::printf("O2EM-NG: BIOS type: Odyssey2 / Videopac G7000\n");
        break;
    case 0xE20A9F41:
        app_data.vpp = 1;
        app_data.bios = ROM_G7400;
        std::printf("O2EM-NG: BIOS type: Videopac+ G7400 (VPP enabled)\n");
        break;
    case 0xA318E8D6:
        app_data.vpp = 0;
        app_data.bios = ROM_C52;
        std::printf("O2EM-NG: BIOS type: French Videopac G7000 / C52\n");
        break;
    case 0x11647CA5:
        app_data.vpp = 1;
        app_data.bios = ROM_JOPAC;
        std::printf("O2EM-NG: BIOS type: Jopac Videopac+ (VPP enabled)\n");
        break;
    default:
        app_data.vpp = 0;
        app_data.bios = ROM_UNKNOWN;
        std::printf("O2EM-NG: BIOS type: unknown (VPP disabled)\n");
        break;
    }
    std::fflush(stdout);

    return true;
}

static bool LoadCart(const std::string& file)
{
    FILE* fn = fopen(file.c_str(), "rb");

    if (!fn)
        return false;

    app_data.crc = crc32_file(file.c_str());

    // C7010 is a normal 2 KiB Videopac cartridge plus an external
    // NSC800/Z80-compatible chess module.
    C7010_ConfigureForCartridge(app_data.crc);

    long size = FileSize(fn);
    // VP31/VP40 use fixed 3 KiB program ROM and MOVX access to the cartridge.
    app_data.exrom = (size == 4096 &&
        (app_data.crc == 0xAFB23F89 || app_data.crc == 0x3BFEF56B ||
         app_data.crc == 0x9B5E9356));
    std::memset(extROM, 0, 4096);

    if ((size % 1024) != 0)
    {
        fclose(fn);
        return false;
    }

    // Clear only the cartridge window of every bank. The low 1 KiB of each
    // rom_table bank is the BIOS image installed by LoadBios() and must stay
    // intact; bytes [1024..4095] are cartridge data and are repopulated below
    // only for the banks this image actually provides. This prevents mapper
    // paths from executing leftover bytes from the previously loaded cart.
    for (int bank = 0; bank < 8; ++bank)
        std::memset(&rom_table[bank][1024], 0, 3072);

    int nb = 0;

    if ((size == 32768) || (size == 65536) || (size == 131072) ||
        (size == 262144) || (size == 524288) || (size == 1048576))
    {
        app_data.megaxrom = 1;
        app_data.bank = 1;

        megarom = (Byte*)malloc(1048576);

        if (!megarom)
        {
            fclose(fn);
            return false;
        }

        if (fread(megarom, size, 1, fn) != 1)
        {
            fclose(fn);
            return false;
        }

        if (size < 65536)
            memcpy(megarom + 32768, megarom, 32768);
        if (size < 131072)
            memcpy(megarom + 65536, megarom, 65536);
        if (size < 262144)
            memcpy(megarom + 131072, megarom, 131072);
        if (size < 524288)
            memcpy(megarom + 262144, megarom, 262144);
        if (size < 1048576)
            memcpy(megarom + 524288, megarom, 524288);

        memcpy(&rom_table[0][1024], megarom + 4096 * 255 + 1024, 3072);

        nb = 1;
    }
    else if ((size % 3072) == 0)
    {
        app_data.three_k = 1;
        nb = static_cast<int>(size / 3072);

        for (int i = nb - 1; i >= 0; i--)
        {
            if (fread(&rom_table[i][1024], 3072, 1, fn) != 1)
            {
                fclose(fn);
                return false;
            }
        }
    }
    else
    {
        nb = static_cast<int>(size / 2048);

        if ((nb == 2) && (app_data.exrom))
        {
            if (fread(&extROM[0], 4096, 1, fn) != 1)
            {
                fclose(fn);
                return false;
            }

            std::memcpy(&rom_table[0][1024], &extROM[1024], 3072);
            nb = 1; // Fixed program mapping; P1 must not switch program banks.
        }
        else
        {
            for (int i = nb - 1; i >= 0; i--)
            {
                if (fread(&rom_table[i][1024], 2048, 1, fn) != 1)
                {
                    fclose(fn);
                    return false;
                }

                memcpy(&rom_table[i][3072], &rom_table[i][2048], 1024);
            }
        }
    }

    fclose(fn);

    rom = rom_table[0];

    if (nb == 1)
        app_data.bank = 1;
    else if (nb == 2)
        app_data.bank = app_data.exrom ? 1 : 2;
    else if (nb == 4)
        app_data.bank = 3;
    else
        app_data.bank = 4;

    if ((rom_table[nb - 1][1024 + 12] == 'O') &&
        (rom_table[nb - 1][1024 + 13] == 'P') &&
        (rom_table[nb - 1][1024 + 14] == 'N') &&
        (rom_table[nb - 1][1024 + 15] == 'B'))
    {
        app_data.openb = 1;
    }

    printf(
        "ROM loaded: %s\n"
        "  size=%ld\n"
        "  crc=%08lX\n"
        "  nb=%d\n"
        "  bank=%d\n"
        "  three_k=%d\n"
        "  megaxrom=%d\n"
        "  exrom=%d\n"
        "  openb=%d\n",
        file.c_str(),
        size,
        app_data.crc,
        nb,
        app_data.bank,
        app_data.three_k,
        app_data.megaxrom,
        app_data.exrom,
        app_data.openb
    );


    return true;
}

bool EmulatorCore_StartRom(const std::string& romPath, RegionMode regionMode, const std::string& biosFile, bool scanlines, bool voiceEnabled, int voiceVolume)
{
    app_data.bank = 0;
    app_data.limit = 0;
    app_data.sound_en = 1;
    app_data.speed = 100;
    app_data.voice = voiceEnabled ? 1 : 0;
    app_data.vvolume = (std::clamp)(voiceVolume, 0, 100);
    app_data.exrom = 0;
    app_data.three_k = 0;
    app_data.crc = 0;
    app_data.euro = 0;
    app_data.openb = 0;
    app_data.vpp = 0;
    app_data.bios = 0;
    app_data.megaxrom = 0;
    app_data.stick[0] = 1;
    app_data.stick[1] = 1;
    app_data.sticknumber[0] = 0;
    app_data.sticknumber[1] = 0;
    app_data.debug = 0;
    app_data.wsize = 2;
    app_data.fullscreen = 0;
    app_data.scanlines = scanlines ? 1 : 0;
    app_data.svolume = 100;
    app_data.vvolume = 100;
    app_data.filter = 0;
    app_data.scoretype = 0;
    app_data.scoreaddress = 0;
    app_data.default_highscore = 0;
    app_data.breakpoint = 65535;

    const char* sdlBasePath = SDL_GetBasePath();
    const std::filesystem::path baseFolder = sdlBasePath ? sdlBasePath : "";
    const std::filesystem::path biosFsPath = baseFolder / "BIOS" / biosFile;
    const std::string biosPath = biosFsPath.string();

    // Development machine selector. It selects the emulation machine only;
    // input bindings, frontend, library and settings are unchanged.
    //
    // Beta 5 release-candidate baseline: both Debug and Release use the NG
    // machine by default. This is exactly the machine Bengt-Ove accepted via
    // the normal Debug shortcut. O2EM_CORE=legacy remains an explicit A/B
    // override; there is no silent legacy release default.
    bool use_ng = true;
    if (const char* core = std::getenv("O2EM_CORE")) {
        if (std::strcmp(core, "ng") == 0)
            use_ng = true;
        else if (std::strcmp(core, "legacy") == 0)
            use_ng = false;
    }

    // Always identify the active machine path at launch. C7010 and other
    // special hardware are part of the NG machine; there is no hidden legacy
    // fallback for a title.
    std::printf("O2EM-NG: ACTIVE CORE: %s\n", use_ng ? "NG" : "LEGACY");
    std::fflush(stdout);

    if (use_ng) {
        const bool pal = regionMode != RegionMode::NTSC;
        return o2em::ng::host::RunSdl(romPath, biosPath, pal,
                                      voiceEnabled, voiceVolume);
    }

    std::printf("O2EM-NG: BIOS requested: %s\n", biosFile.c_str());
    std::printf("O2EM-NG: BIOS resolved path: %s\n", biosPath.c_str());
    std::printf("O2EM-NG: BIOS file exists: %s\n",
        std::filesystem::is_regular_file(biosFsPath) ? "YES" : "NO");
    std::fflush(stdout);

    unsigned long biosCrc = 0;

    if (!LoadBios(biosPath, biosCrc))
    {
        SDL_ShowSimpleMessageBox(
            SDL_MESSAGEBOX_ERROR,
            "O2EM-NG Core",
            ("Failed to load BIOS:\n" + biosPath).c_str(),
            nullptr);

        return false;
    }

    printf("O2EM-NG: BIOS loaded OK: %s  CRC=%08lX  core_type=%d  vpp=%d\n",
        biosPath.c_str(),
        biosCrc,
        app_data.bios,
        app_data.vpp);
    std::fflush(stdout);

    if (!LoadCart(romPath))
    {
        SDL_ShowSimpleMessageBox(
            SDL_MESSAGEBOX_ERROR,
            "O2EM-NG Core",
            "Failed to load ROM.",
            nullptr);

        return false;
    }

    if (C7010_IsEnabled())
    {
        namespace fs = std::filesystem;
        const fs::path firmwarePath = fs::path("BIOS") / "C7010" / "c7010_z80.bin";
        C7010_LoadFirmware(firmwarePath.string().c_str());
        C7010_Reset();
    }

    key_done = 0;
    key_debug = 0;

    if (regionMode == RegionMode::PAL)
    {
        printf("O2EM-NG: Region setting: PAL\n");
        O2EM_SetRegionModeOverride(1);
    }
    else if (regionMode == RegionMode::NTSC)
    {
        printf("O2EM-NG: Region setting: NTSC\n");
        O2EM_SetRegionModeOverride(0);
    }
    else
    {
        printf("O2EM-NG: Region setting: AUTO\n");
        O2EM_SetRegionModeOverride(-1);
    }

    init_cpu();
    init_system();
    init_audio();

    // Opt-in observational diagnostic (Helicopter Rescue+ freeze). Inert unless
    // O2EM_G7400_FREEZE_TRACE is set and the cartridge CRC matches.
    mcs48::G7400FreezeTrace_Configure(romPath.c_str(), app_data.crc,
        biosFile.c_str(),
        regionMode == RegionMode::PAL ? "PAL"
            : regionMode == RegionMode::NTSC ? "NTSC" : "AUTO",
        app_data.vpp);

    // Reference-derived PAL vertical raster timing (standard G7000/G7400 PAL).
    VM_ConfigurePalRasterTiming();

#if defined(_DEBUG)
    VDCStub_ShowMessage("ACTIVE CORE: LEGACY");
#endif

    run();

    mcs48::G7400FreezeTrace_Shutdown();

    return true;
}