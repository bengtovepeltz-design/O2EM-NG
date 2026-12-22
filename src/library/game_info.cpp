#include "game_info.h"

#include <cctype>
#include <string>
#include <string.h>

namespace
{
    std::string NormalizedVoiceValue(const std::string& value)
    {
        std::size_t begin = 0;
        std::size_t end = value.size();
        while (begin < end &&
            std::isspace(static_cast<unsigned char>(value[begin])))
            ++begin;
        while (end > begin &&
            std::isspace(static_cast<unsigned char>(value[end - 1])))
            --end;
        std::string result = value.substr(begin, end - begin);
        for (char& character : result)
        {
            character = static_cast<char>(
                std::tolower(static_cast<unsigned char>(character)));
        }
        return result;
    }
}

int VoiceModuleState(const std::string& value)
{
    const std::string normalized = NormalizedVoiceValue(value);
    if (normalized == "yes" || normalized == "true" || normalized == "1")
        return 1;
    if (normalized == "no" || normalized == "false" || normalized == "0")
        return 0;
    return -1;
}

std::string VoiceModuleDisplayValue(const std::string& value)
{
    const int state = VoiceModuleState(value);
    if (state == 1) return "Yes";
    if (state == 0) return "No";
    return value.empty() ? std::string("Unknown") : value;
}

const char* RomEditionLabel(int value)
{
    switch (value)
    {
    case 1: return "Videopac \xE2\x80\x93 Europe";
    case 2: return "Odyssey\xC2\xB2 \xE2\x80\x93 USA";
    case 3: return "Odyssey \xE2\x80\x93 Brazil";
    default: return "Other / Unknown";
    }
}

const char* RegionOverrideLabel(int value)
{
    switch (value)
    {
    case 1: return "PAL";
    case 2: return "NTSC";
    default: return "Global";
    }
}

int ParseVideopacNumberFromFilename(const std::string& romId)
{
        // The official cartridge ID is the two-digit number immediately
        // following the vp_ prefix. Suffixes such as _12, _16, alt or hack
        // do not change the ID used by manuals and other media.
        if (romId.size() < 5)
            return 0;

        std::string lower = romId;
        for (char& character : lower)
        {
            character = static_cast<char>(
                std::tolower(static_cast<unsigned char>(character)));
        }

        if (lower.rfind("vp_", 0) != 0)
            return 0;

        const unsigned char first = static_cast<unsigned char>(lower[3]);
        const unsigned char second = static_cast<unsigned char>(lower[4]);
        if (!std::isdigit(first) || !std::isdigit(second))
            return 0;

    const int number = (lower[3] - '0') * 10 + (lower[4] - '0');
    return number >= 1 && number <= 99 ? number : 0;
}

std::string ParseVideopacCatalogIdFromFilename(const std::string& filename)
{
    std::string lower = filename;
    for (char& c : lower) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (lower.rfind("vp_", 0) == 0 && lower.size() >= 5 &&
        std::isdigit(static_cast<unsigned char>(lower[3])) &&
        std::isdigit(static_cast<unsigned char>(lower[4])))
    {
        // Patch 0031: catalogue IDs must keep the '+' variant as part of the
        // identity. The master catalogue (Gamelist.txt) spells Videopac+
        // cartridges as vp_NNpl.bin, vp_NN_12.bin, vp_NN_12fix.bin or
        // vp_NN_16.bin; installed ROMs usually use vp_NN+.bin. All of these
        // denote the SAME catalogue identity (54+), never the plain number.
        std::string id = filename.substr(3, 2);
        const std::string lowerSuffix = lower.substr(5);
        const bool plusVariant =
            (filename.size() > 5 && filename[5] == '+') ||
            lowerSuffix.rfind("pl", 0) == 0 ||          // vp_54pl.bin
            lowerSuffix.rfind("_12", 0) == 0 ||         // vp_55_12.bin / _12fix
            lowerSuffix.rfind("_16", 0) == 0;           // vp_59_16.bin / vp_60_16.bin
        if (plusVariant) id += "+";
        return id;
    }
    // Expansion modules may use their hardware designation as catalogue ID.
    if (lower.find("c7010") != std::string::npos) return "C7010";
    if (lower.find("c7420") != std::string::npos) return "C7420";
    return {};
}

bool CatalogIdMatchesFilename(const std::string& catalogId,
    const std::string& romFilename)
{
    // Derive the catalogue ID the file itself denotes and compare exactly.
    // '+' is part of the identity: 54 != 54+. Canonical catalogue spellings
    // (vp_54pl.bin, vp_55_12.bin, vp_59_16.bin, vp_54+.bin) all map to the
    // same 54+/55+ style ID as their user-visible filename spellings.
    if (catalogId.empty() || romFilename.empty())
        return false;
    return _stricmp(ParseVideopacCatalogIdFromFilename(romFilename).c_str(),
        catalogId.c_str()) == 0;
}

GameInfo MakeGameInfo(const RomEntry& rom)
{
    GameInfo game;

    game.rom = rom;
    game.videopacNumber = ParseVideopacNumberFromFilename(rom.info.romId);
    game.catalogId = ParseVideopacCatalogIdFromFilename(rom.info.romId);
    game.title = rom.name;
    game.sortTitle = rom.name;
    // Genre is display metadata and is populated only by the user database or
    // metadata files. rom.info.displayCategory is a ROM classification
    // (Odyssey2/Videopac/Other/Homebrew/Prototype), not a game genre.
    // The '+' suffix is part of the identity, so a ROM such as vp_55_12.bin
    // is Videopac+ even when the generic classifier only sees the _12 marker.
    const bool plusVariant = rom.info.plus ||
        (!game.catalogId.empty() && game.catalogId.back() == '+');
    game.videopacPlusState = plusVariant ? 1 : 0;
    game.videopacPlus = plusVariant ? "Yes" : "No";
    game.romPath = std::filesystem::path(rom.path);
    game.filename = game.romPath.filename().string();

    return game;
}


void ApplyCatalogFallbacks(GameInfo& game)
{
    // This is deliberately conservative. Gamelist.txt provides titles and
    // categories, but not complete release metadata. Never overwrite values
    // supplied by METADATA files or the user database.
    const bool officialVideopac =
        game.videopacNumber > 0 &&
        (game.genre.empty() ||
         game.genre == "Official Videopac" ||
         game.genre == "Videopac");

    if (!officialVideopac)
        return;

    // Genre is deliberately not filled here. It must come from verified
    // database or metadata values; an empty genre is displayed as "-" rather
    // than being replaced by a platform or catalogue category.

    if (game.publisher.empty())
        game.publisher = "Philips";

    if (game.players.empty())
        game.players = "See original manual";

    if (game.controls.empty())
        game.controls = "Joystick / game-specific controls";

    if (game.shortDescription.empty())
    {
        game.shortDescription =
            "Official Philips Videopac G7000 cartridge #" +
            std::to_string(game.videopacNumber) + ".";
    }

    if (game.description.empty())
    {
        game.description = game.title +
            " is an official Philips Videopac G7000 cartridge. "
            "Open the Manual tab for the original game instructions.";
    }

    if (game.voiceModule.empty())
        game.voiceModule = "See original manual";

    if (game.rating.empty())
        game.rating = "Not rated";
}
