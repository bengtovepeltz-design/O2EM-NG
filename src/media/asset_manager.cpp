#include "asset_manager.h"

#include <algorithm>
#include <cctype>
#include <iterator>
#include <system_error>
#include <vector>

#include "../library/game_info.h"
#include "../library/game_library.h"

namespace
{
    using Path = std::filesystem::path;

    const char* ScreenshotExtensions[] = { ".jpg", ".png", ".jpeg", ".gif", ".bmp", ".webp", ".mp4" };

    const char* ImageExtensions[] =
    {
        ".jpg", ".png", ".jpeg", ".gif", ".bmp", ".webp"
    };

    const char* ManualExtensions[] =
    {
        ".pdf", ".txt", ".html", ".htm"
    };

    bool IsRegularFile(const Path& path)
    {
        std::error_code error;
        return std::filesystem::is_regular_file(path, error) && !error;
    }

    bool IsDirectory(const Path& path)
    {
        std::error_code error;
        return std::filesystem::is_directory(path, error) && !error;
    }

    std::string ToLower(std::string value)
    {
        std::transform(
            value.begin(),
            value.end(),
            value.begin(),
            [](unsigned char character)
            {
                return static_cast<char>(std::tolower(character));
            });

        return value;
    }

    bool HasExtension(
        const Path& path,
        const char* const* extensions,
        std::size_t extensionCount)
    {
        const std::string extension = ToLower(path.extension().string());

        for (std::size_t index = 0; index < extensionCount; ++index)
        {
            if (extension == extensions[index])
                return true;
        }

        return false;
    }

    void AddCandidates(
        std::vector<Path>& candidates,
        const Path& folder,
        const std::string& baseName,
        const char* const* extensions,
        std::size_t extensionCount)
    {
        if (baseName.empty())
            return;

        for (std::size_t index = 0; index < extensionCount; ++index)
            candidates.push_back(folder / (baseName + extensions[index]));
    }

    Path FindFirstExisting(const std::vector<Path>& candidates)
    {
        for (const Path& candidate : candidates)
        {
            if (IsRegularFile(candidate))
                return candidate;
        }

        return {};
    }

    std::string TwoDigitNumber(int number)
    {
        if (number <= 0 || number > 99)
            return {};

        std::string value = std::to_string(number);
        if (value.size() == 1)
            value.insert(value.begin(), '0');

        return value;
    }

    std::vector<std::string> MediaKeys(const GameInfo& game)
    {
        std::vector<std::string> keys;
        auto add = [&](std::string value)
        {
            if (value.empty()) return;
            const std::string lower = ToLower(value);
            for (const std::string& existing : keys)
                if (ToLower(existing) == lower) return;
            keys.push_back(value);
        };

        add(game.catalogId);
        add(TwoDigitNumber(game.videopacNumber));
        if (!game.romPath.empty()) add(game.romPath.stem().string());
        if (!game.filename.empty()) add(Path(game.filename).stem().string());
        return keys;
    }

    // Stable identity keys for per-game screenshots. This mirrors the Import
    // Center's MediaKeyFor() priority: an explicit catalogue ID wins (so 11 and
    // 11+ stay distinct), otherwise the two-digit number, otherwise the ROM or
    // filename stem. History/tool versions that add or omit a "vp_" prefix are
    // accepted as aliases; the filename stem is used when the ROM file is not
    // installed, so an empty romPath never widens the match.
    std::vector<std::string> ScreenshotKeys(const GameInfo& game)
    {
        std::vector<std::string> keys;
        auto add = [&](const std::string& value)
        {
            if (value.empty()) return;
            const std::string lower = ToLower(value);
            for (const std::string& existing : keys)
                if (ToLower(existing) == lower) return;
            keys.push_back(value);
        };
        auto addWithVpAlias = [&](const std::string& value)
        {
            if (value.empty()) return;
            add(value);
            const std::string lower = ToLower(value);
            if (lower.rfind("vp_", 0) == 0 && value.size() > 3)
                add(value.substr(3));
            else
                add("vp_" + value);
        };

        if (!game.catalogId.empty())
        {
            addWithVpAlias(game.catalogId);
        }
        else
        {
            const std::string number = TwoDigitNumber(game.videopacNumber);
            if (!number.empty()) addWithVpAlias(number);
        }
        if (!game.romPath.empty() && !game.romPath.stem().empty())
            addWithVpAlias(game.romPath.stem().string());
        if (!game.filename.empty())
        {
            const std::string stem = Path(game.filename).stem().string();
            if (!stem.empty()) addWithVpAlias(stem);
        }
        return keys;
    }

    bool StartsWith(const std::string& value, const std::string& prefix)
    {
        return value.size() >= prefix.size() &&
            value.compare(0, prefix.size(), prefix) == 0;
    }

    bool IsPlusVariant(const GameInfo& game)
    {
        const std::string stem = ToLower(game.romPath.stem().string());
        return stem.find("pl") != std::string::npos ||
               stem.find("_12") != std::string::npos ||
               stem.find("_16") != std::string::npos;
    }

    struct BoxArtAlias
    {
        const char* romFilename;
        const char* imageFilename;
    };

    // Explicit fallbacks for regional covers that cannot be derived from the
    // catalogue ID or ROM stem. They are only consulted when the normal
    // lookup returns nothing, so an existing user cover is never replaced.
    constexpr BoxArtAlias BoxArtAliases[] =
    {
        { "br_55.bin", "55_brazil_plastic_front.jpg" },
        { "br_58.bin", "58_brazil_plastic_front.jpg" },
        { "br_frogger.bin", "frogger_brazil_front.jpg" },
        { "br_popeye.bin", "popeye_brazil_front.jpg" },
        { "br_super-cobra.bin", "supercobra_brazil_front.jpg" },
        { "pr_mission-impossible.bin", "mission_impossible_plastic_brazil_front.jpg" },
        { "csv1.bin", "csv1_cover.jpg" },
        { "o2_06.bin", "Computer Intro (1980)(Philips)(US)_plastic_front.png" },
        { "o2_19.bin", "out_of_this_world_front.jpg" },
        { "o2_39.bin", "nimble_numbers_ned_front.jpg" },
        { "o2_40.bin", "typetell_front.jpg" },
        { "vp_a.bin", "Newscaster (1980)(Philips)(EU)_plastic_front.png" },
        { "o2_07.bin", "02_us_cardboard_front.jpg" },
        { "o2_10.bin", "10_us_cardboard_front.jpg" },
        { "o2_11.bin", "11_us_cardboard_front.jpg" },
        { "o2_14.bin", "18_us_cardboard_front.jpg" },
        { "o2_16.bin", "14_us_cardboard_front.jpg" },
        { "o2_21.bin", "15_us_cardboard_front.jpg" },
        { "o2_30.bin", "34_us_cardboard_front2.jpg" },
        { "o2_33.bin", "a_us_cardboard_front.jpg" },
        { "o2_35.bin", "38_us_cardboard_front.jpg" },
        { "o2_41.bin", "20_us_cardboard_front.jpg" },
        { "o2_43.bin", "43_us_cardboard_front.jpg" },
        { "o2_45.bin", "51_us_cardboard_front.jpg" },
        { "o2_46.bin", "49_us_cardboard_front.jpg" },
        { "Nightmare (Europe).bin", "53+_plastic_front.jpg" }
    };

    Path FindExplicitBoxArtAlias(const Path& folder, const GameInfo& game)
    {
        if (!IsDirectory(folder) || game.filename.empty())
            return {};

        const std::string filename = ToLower(game.filename);
        for (const BoxArtAlias& alias : BoxArtAliases)
        {
            if (filename != ToLower(alias.romFilename))
                continue;

            const Path candidate = folder / alias.imageFilename;
            if (IsRegularFile(candidate))
                return candidate;
            break;
        }

        return {};
    }

    // Correct the Videopac+ naming convention ("52plus_plastic_front", not
    // "52+plus_plastic_front"). Used only as a last resort, so existing
    // NN+_... and base covers stay untouched.
    Path FindPlusBoxArtFallback(const Path& folder, const GameInfo& game)
    {
        if (!IsDirectory(folder))
            return {};

        const bool plusVariant = IsPlusVariant(game) ||
            (!game.catalogId.empty() && game.catalogId.back() == '+');
        if (!plusVariant)
            return {};

        const std::vector<std::string> keys = MediaKeys(game);
        if (keys.empty())
            return {};

        std::string number = keys.front();
        if (!number.empty() && number.back() == '+')
            number.pop_back();

        const char* plusSuffixes[] =
        {
            "plus_plastic_front",
            "plus_plastic_cover",
            "plus_cardboard_front",
            "plus_jopac_plastic_front"
        };

        std::vector<Path> candidates;
        for (const char* suffix : plusSuffixes)
        {
            AddCandidates(
                candidates,
                folder,
                number + suffix,
                ImageExtensions,
                std::size(ImageExtensions));
        }

        return FindFirstExisting(candidates);
    }

    void AddOfficialBoxCandidates(
        std::vector<Path>& candidates,
        const Path& folder,
        const GameInfo& game)
    {
        const std::vector<std::string> keys = MediaKeys(game);
        if (keys.empty())
            return;
        const std::string number = keys.front();

        const bool plusVariant = IsPlusVariant(game);

        const char* regularSuffixes[] =
        {
            "_plastic_front",
            "_plastic_cover",
            "_cardboard_front",
            "_canada_front",
            "_us_cardboard_front",
            "_radiola_plastic_front",
            "_jopac_plastic_front"
        };

        const char* plusSuffixes[] =
        {
            "plus_plastic_front",
            "plus_plastic_cover",
            "plus_cardboard_front",
            "plus_jopac_plastic_front"
        };

        auto addRegular = [&]()
        {
            for (const char* suffix : regularSuffixes)
            {
                AddCandidates(
                    candidates,
                    folder,
                    number + suffix,
                    ImageExtensions,
                    std::size(ImageExtensions));
            }
        };

        auto addPlus = [&]()
        {
            for (const char* suffix : plusSuffixes)
            {
                AddCandidates(
                    candidates,
                    folder,
                    number + suffix,
                    ImageExtensions,
                    std::size(ImageExtensions));
            }
        };

        if (plusVariant)
        {
            addPlus();
            addRegular();
        }
        else
        {
            addRegular();
            addPlus();
        }
    }

    Path FindImage(
        const Path& folder,
        const GameInfo& game,
        bool includeOfficialBoxNames)
    {
        if (!IsDirectory(folder))
            return {};

        std::vector<Path> candidates;

        if (includeOfficialBoxNames)
        {
            AddOfficialBoxCandidates(candidates, folder, game);
            // Imported covers also work for games without a catalogue ID.
            for (const std::string& key : MediaKeys(game))
                AddCandidates(candidates, folder, key + "_plastic_front",
                    ImageExtensions, std::size(ImageExtensions));
        }

        AddCandidates(
            candidates,
            folder,
            game.romPath.stem().string(),
            ImageExtensions,
            std::size(ImageExtensions));

        AddCandidates(
            candidates,
            folder,
            game.filename.empty()
                ? std::string()
                : Path(game.filename).stem().string(),
            ImageExtensions,
            std::size(ImageExtensions));

        return FindFirstExisting(candidates);
    }

    Path FindManualFile(const Path& folder, const GameInfo& game)
    {
        if (!IsDirectory(folder))
            return {};

        const std::vector<std::string> keys = MediaKeys(game);
        if (keys.empty())
            return {};

        std::vector<std::string> requiredPrefixes;
        for (const std::string& key : keys)
            requiredPrefixes.push_back(ToLower(key + "_"));
        std::vector<Path> matches;

        std::error_code error;
        for (std::filesystem::directory_iterator iterator(folder, error), end;
             !error && iterator != end;
             iterator.increment(error))
        {
            const Path path = iterator->path();
            if (!IsRegularFile(path) ||
                !HasExtension(path, ManualExtensions, std::size(ManualExtensions)))
            {
                continue;
            }

            const std::string filename = ToLower(path.filename().string());
            for (const std::string& prefix : requiredPrefixes)
            {
                if (filename.rfind(prefix, 0) == 0)
                {
                    matches.push_back(path);
                    break;
                }
            }
        }

        if (matches.empty())
            return {};

        std::sort(matches.begin(), matches.end());
        return matches.front();
    }

    std::vector<Path> FindScreenshots(const Path& folder, const GameInfo& game)
    {
        std::vector<Path> screenshots;
        if (!IsDirectory(folder))
            return screenshots;

        const std::vector<std::string> keys = ScreenshotKeys(game);
        const std::string romStem = !game.romPath.empty()
            ? game.romPath.stem().string()
            : std::string();
        const std::string filenameStem = !game.filename.empty()
            ? Path(game.filename).stem().string()
            : std::string();
        // Use the installed ROM stem when available and the catalogue filename
        // stem when the ROM is missing. Never pass an empty stem to folder /
        // stem(): on Windows that resolves to the SCREENSHOTS folder itself.
        const std::string folderStem = !romStem.empty() ? romStem : filenameStem;
        const bool safeFolderStem = !folderStem.empty() &&
            folderStem != "." && folderStem != ".." &&
            folderStem.find_first_of("/\\") == std::string::npos;

        auto collectDirectory = [&](const Path& directory)
        {
            if (!IsDirectory(directory))
                return;

            std::error_code error;
            for (std::filesystem::directory_iterator iterator(directory, error), end;
                 !error && iterator != end;
                 iterator.increment(error))
            {
                const Path path = iterator->path();
                if (IsRegularFile(path) &&
                    HasExtension(path, ScreenshotExtensions, std::size(ScreenshotExtensions)))
                {
                    screenshots.push_back(path);
                }
            }
        };

        if (safeFolderStem)
            collectDirectory(folder / folderStem);

        if (!keys.empty())
        {
            std::error_code error;
            for (std::filesystem::directory_iterator iterator(folder, error), end;
                 !error && iterator != end;
                 iterator.increment(error))
            {
                const Path path = iterator->path();
                if (!IsRegularFile(path) ||
                    !HasExtension(path, ScreenshotExtensions, std::size(ScreenshotExtensions)))
                {
                    continue;
                }

                const std::string candidateStem = ToLower(path.stem().string());
                bool matchesKey = false;
                for (const std::string& keyValue : keys)
                {
                    const std::string key = ToLower(keyValue);
                    if (key.empty()) continue;
                    const std::string prefix = key + "_screenshot";
                    if (StartsWith(candidateStem, prefix + "_") ||
                        candidateStem == prefix)
                    {
                        matchesKey = true;
                        break;
                    }
                }

                if (matchesKey)
                    screenshots.push_back(path);
            }
        }

        std::sort(screenshots.begin(), screenshots.end());
        screenshots.erase(
            std::unique(screenshots.begin(), screenshots.end()),
            screenshots.end());

        return screenshots;
    }
}

AssetManager::AssetManager(const std::filesystem::path& basePath)
{
    SetBasePath(basePath);
}

void AssetManager::SetBasePath(const std::filesystem::path& basePath)
{
    basePath_ = basePath.empty()
        ? std::filesystem::current_path()
        : basePath;
}

const std::filesystem::path& AssetManager::BasePath() const noexcept
{
    return basePath_;
}

std::filesystem::path AssetManager::FindBoxArt(const GameInfo& game) const
{
    const Path folder = basePath_ / "BOXART";
    Path path = FindImage(folder, game, true);
    if (path.empty())
        path = FindExplicitBoxArtAlias(folder, game);
    if (path.empty())
        path = FindPlusBoxArtFallback(folder, game);
    return path;
}

std::filesystem::path AssetManager::FindCartridge(const GameInfo& game) const
{
    Path path = FindImage(basePath_ / "CARTRIDGES", game, false);
    if (path.empty())
        path = FindImage(basePath_ / "CARTRIDGE", game, false);

    return path;
}

std::filesystem::path AssetManager::FindManual(const GameInfo& game) const
{
    Path path = FindManualFile(basePath_ / "MANUALS", game);
    if (path.empty())
        path = FindManualFile(basePath_ / "MANUAL", game);

    return path;
}

void AssetManager::Populate(GameInfo& game) const
{
    game.boxArt = FindBoxArt(game);
    game.cartridge = FindCartridge(game);
    if (game.manual.empty() || !IsRegularFile(game.manual))
        game.manual = FindManual(game);
    game.screenshots = FindScreenshots(basePath_ / "SCREENSHOTS", game);
}

void AssetManager::Populate(GameLibrary& library) const
{
    for (GameInfo& game : library.Games())
        Populate(game);
}
