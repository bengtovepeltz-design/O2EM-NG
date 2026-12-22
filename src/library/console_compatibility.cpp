#include "console_compatibility.h"

#include <algorithm>
#include <cctype>
#include <string>

#include "game_info.h"

namespace
{
    std::string NormalizedCatalogId(const std::string& value)
    {
        const auto first = std::find_if_not(value.begin(), value.end(),
            [](unsigned char c) { return std::isspace(c) != 0; });
        const auto last = std::find_if_not(value.rbegin(), value.rend(),
            [](unsigned char c) { return std::isspace(c) != 0; }).base();
        if (first >= last)
            return {};

        std::string result(first, last);
        std::transform(result.begin(), result.end(), result.begin(),
            [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        return result;
    }

    bool IsPlusVariant(const std::string& catalogId)
    {
        return !catalogId.empty() && catalogId.back() == '+';
    }

    // Official Videopac catalogue identities are two digits plus an optional
    // '+' variant. C7010/C7420 and homebrew prefixes are intentionally not
    // treated as verified G7000/G7400 cartridge identities.
    bool IsOfficialCatalogueId(const std::string& catalogId)
    {
        if (catalogId.size() < 2 || catalogId.size() > 3)
            return false;
        if (!std::isdigit(static_cast<unsigned char>(catalogId[0])) ||
            !std::isdigit(static_cast<unsigned char>(catalogId[1])))
            return false;
        if (catalogId.size() == 3 && catalogId[2] != '+')
            return false;
        const int number = (catalogId[0] - '0') * 10 + (catalogId[1] - '0');
        return number >= 1 && number <= 99;
    }

    struct VerifiedEntry
    {
        const char* catalogId;
        ConsoleCompatibilityState g7000;
        ConsoleCompatibilityState g7400;
        ConsoleTarget preferred;
    };

    // Verified with the project's own Gamelist.txt and videopac.xml evidence:
    //   * "+: Videopac+ games, compatible with Videopac"
    //   * the dagger-marked 56/59/60 are "not playable on Videopac".
    // VP01/VP01+, VP53/VP53+, Killer Bees and the G7400-only titles are kept
    // explicit so later rule changes can never silently reclassify them.
    constexpr VerifiedEntry kVerifiedEntries[] = {
        {"01",   ConsoleCompatibilityState::Compatible,   ConsoleCompatibilityState::Compatible,   ConsoleTarget::G7000},
        {"01+",  ConsoleCompatibilityState::Compatible,   ConsoleCompatibilityState::Compatible,   ConsoleTarget::G7400},
        {"52+",  ConsoleCompatibilityState::Compatible,   ConsoleCompatibilityState::Compatible,   ConsoleTarget::G7400},
        {"53",   ConsoleCompatibilityState::Compatible,   ConsoleCompatibilityState::Compatible,   ConsoleTarget::G7000},
        {"53+",  ConsoleCompatibilityState::Compatible,   ConsoleCompatibilityState::Compatible,   ConsoleTarget::G7400},
        {"56+",  ConsoleCompatibilityState::Incompatible, ConsoleCompatibilityState::Compatible,   ConsoleTarget::G7400},
        {"59+",  ConsoleCompatibilityState::Incompatible, ConsoleCompatibilityState::Compatible,   ConsoleTarget::G7400},
        {"60+",  ConsoleCompatibilityState::Incompatible, ConsoleCompatibilityState::Compatible,   ConsoleTarget::G7400}
    };

    ConsoleCompatibilityState StateFromTriState(int value,
        ConsoleCompatibilityState fallback)
    {
        if (value == 1)
            return ConsoleCompatibilityState::Compatible;
        if (value == 0)
            return ConsoleCompatibilityState::Incompatible;
        return fallback;
    }

    ConsoleTarget TargetFromPreference(int value, ConsoleTarget fallback)
    {
        if (value == 1)
            return ConsoleTarget::G7000;
        if (value == 2)
            return ConsoleTarget::G7400;
        if (value == 0)
            return ConsoleTarget::None;
        return fallback;
    }
}

bool GameUsesPlusGraphics(const GameInfo& game)
{
    if (game.videopacPlusState >= 0)
        return game.videopacPlusState != 0;
    return game.rom.info.plus ||
        IsPlusVariant(NormalizedCatalogId(game.catalogId));
}

ConsoleCompatibility ResolveConsoleCompatibility(const GameInfo& game)
{
    ConsoleCompatibility result;

    const std::string catalogId = NormalizedCatalogId(game.catalogId);
    const bool official = game.rom.info.official || IsOfficialCatalogueId(catalogId);
    const bool plus = GameUsesPlusGraphics(game);

    bool tableHit = false;
    for (const VerifiedEntry& entry : kVerifiedEntries)
    {
        if (catalogId == entry.catalogId)
        {
            result.g7000 = entry.g7000;
            result.g7400 = entry.g7400;
            result.preferred = entry.preferred;
            result.verified = true;
            tableHit = true;
            break;
        }
    }

    if (!tableHit && official)
    {
        if (game.rom.info.requiresG7400OrJopac)
        {
            result.g7000 = ConsoleCompatibilityState::Incompatible;
            result.g7400 = ConsoleCompatibilityState::Compatible;
            result.preferred = ConsoleTarget::G7400;
        }
        else
        {
            // The G7400 is backward compatible with standard Videopac
            // cartridges and with the '+' releases documented as
            // "compatible with Videopac"; those simply show standard graphics.
            result.g7000 = ConsoleCompatibilityState::Compatible;
            result.g7400 = ConsoleCompatibilityState::Compatible;
            result.preferred = plus ? ConsoleTarget::G7400 : ConsoleTarget::G7000;
        }
    }

    if (official)
    {
        // A standard cartridge has no Plus graphics. A '+' release does,
        // even when it is one of the titles that cannot run on G7000.
        result.plusGraphics = plus
            ? ConsoleCompatibilityState::Compatible
            : ConsoleCompatibilityState::Incompatible;
    }

    // Optional METADATA overrides always win for the field they specify.
    if (game.compatibleG7000 >= 0 || game.compatibleG7400 >= 0 ||
        game.preferredConsole >= 0 || game.enhancedPlusGraphics >= 0)
    {
        result.verified = true;
    }
    result.g7000 = StateFromTriState(game.compatibleG7000, result.g7000);
    result.g7400 = StateFromTriState(game.compatibleG7400, result.g7400);
    result.plusGraphics = StateFromTriState(game.enhancedPlusGraphics,
        result.plusGraphics);
    result.preferred = TargetFromPreference(game.preferredConsole, result.preferred);
    result.graphicsNote = game.graphicsNote;

    // A console that is not compatible can never be the automatic choice.
    if (result.preferred == ConsoleTarget::G7000 &&
        result.g7000 != ConsoleCompatibilityState::Compatible)
    {
        result.preferred = ConsoleTarget::None;
    }
    if (result.preferred == ConsoleTarget::G7400 &&
        result.g7400 != ConsoleCompatibilityState::Compatible)
    {
        result.preferred = ConsoleTarget::None;
    }
    // If manual corrections leave exactly one compatible console, use it.
    if (result.preferred == ConsoleTarget::None)
    {
        if (result.g7000 == ConsoleCompatibilityState::Compatible &&
            result.g7400 != ConsoleCompatibilityState::Compatible)
            result.preferred = ConsoleTarget::G7000;
        else if (result.g7400 == ConsoleCompatibilityState::Compatible &&
                 result.g7000 != ConsoleCompatibilityState::Compatible)
            result.preferred = ConsoleTarget::G7400;
    }

    return result;
}

const char* ConsoleTargetName(ConsoleTarget target)
{
    switch (target)
    {
    case ConsoleTarget::G7000: return "G7000";
    case ConsoleTarget::G7400: return "G7400";
    default: return "";
    }
}
