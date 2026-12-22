#pragma once

#include <ctime>
#include <filesystem>
#include <string>
#include <vector>

#include "../../rom_browser.h"

// Complete collection-facing description of one game.
struct GameInfo
{
    // Real SQLite primary key (games.id) of this library entry. Read-only
    // display identity; never derived from filename, catalogue number or list
    // position. 0 means the row has not been matched to a database record.
    long long databaseId = 0;
    int videopacNumber = 0;
    // Editable European catalogue identity, e.g. 10, 11+, 54+, C7010.
    // This is metadata; rom_filename remains the stable database key.
    std::string catalogId;

    std::string title;
    std::string sortTitle;
    std::string filename;

    std::string year;
    std::string publisher;
    std::string developer;
    // Display genre only: populated by the user database or METADATA files.
    // Never derived from rom.info.displayCategory or the catalogue category.
    std::string genre;
    std::string players;
    std::string controls;
    std::string voiceModule;
    std::string videopacPlus;
    std::string rating;
    // ROM release edition. -1 = no user override / undetermined, 0 = other
    // or unknown, 1 = Videopac Europe, 2 = Odyssey2 USA, 3 = Odyssey Brazil.
    // This is presentation metadata only and never changes BIOS, region or
    // compatibility rules.
    int romEdition = -1;
    // Requested video region for this game: 0 = use the global setting,
    // 1 = force PAL, 2 = force NTSC. This is a launch preference, separate
    // from the ROM edition and from the global region setting. It never
    // changes the global setting or the G7000/G7400 hardware profile.
    int regionOverride = 0;
    // Optional G7000 / G7400 compatibility overrides from METADATA files.
    // -1 = not specified, 0 = incompatible, 1 = compatible. They refine the
    // verified catalogue rules in console_compatibility.cpp and are never
    // written to o2em-ng.db by the metadata engine itself.
    int compatibleG7000 = -1;
    int compatibleG7400 = -1;
    // -1 = not specified, 0 = no preference, 1 = G7000, 2 = G7400.
    int preferredConsole = -1;
    // -1 = not specified, 0 = no enhanced Plus graphics, 1 = enhanced.
    int enhancedPlusGraphics = -1;
    // Videopac+ classification: -1 = not specified, 0 = No, 1 = Yes.
    int videopacPlusState = -1;
    std::string graphicsNote;
    // Personal user rating: 0 = not rated, 1..5 = stars. Stored in the
    // separate games.user_rating column; unrelated to the legacy free-text
    // `rating` metadata field above, which is preserved for compatibility.
    int userRating = 0;
    std::string shortDescription;
    std::string description;
    std::string trivia;

    std::filesystem::path romPath;
    std::filesystem::path boxArt;
    std::filesystem::path cartridge;
    std::filesystem::path manual;
    std::vector<std::filesystem::path> screenshots;

    bool favorite = false;
    int playCount = 0;
    std::time_t lastPlayed = 0;

    RomEntry rom;
};

// Returns the official two-digit Videopac number from filenames such as
// vp_40.bin, or 0 when the filename does not contain a valid official ID.
int ParseVideopacNumberFromFilename(const std::string& filename);
std::string ParseVideopacCatalogIdFromFilename(const std::string& filename);

// True when a catalogue ID and a ROM filename denote the SAME entry
// (e.g. "54+" <-> vp_54+.bin). Catalogue identity includes the '+' variant:
// 54 and 54+ are independent entries and neither implies the other. Used to
// keep the library, Game Information and the actual ROM directory in exact
// agreement when coloring the catalogue number.
bool CatalogIdMatchesFilename(const std::string& catalogId,
    const std::string& romFilename);

GameInfo MakeGameInfo(const RomEntry& rom);

// Fills only missing fields with conservative, clearly generic catalog data.
// Imported/user metadata always remains authoritative.
void ApplyCatalogFallbacks(GameInfo& game);

// The Voice metadata helpers. The database keeps the historical free-text
// voice_module value; these helpers interpret only the recognised Yes/No
// spellings. Anything else remains unknown and is preserved verbatim.
int VoiceModuleState(const std::string& value);       // -1 unknown, 0 No, 1 Yes
std::string VoiceModuleDisplayValue(const std::string& value);

// Compact display label for the ROM release edition. -1 and 0 both read as
// Other / Unknown; the distinction is only used internally to decide whether
// a stored user choice exists.
const char* RomEditionLabel(int value);
// Requested launch region: 0 = Global, 1 = PAL, 2 = NTSC. Invalid values are
// displayed as Global and are treated as Global by the launcher.
const char* RegionOverrideLabel(int value);
