#pragma once

#include <cstddef>
#include <filesystem>
#include <string>
#include <ctime>
#include <vector>

class GameLibrary;
struct GameInfo;

struct ProjectPage
{
    std::string pageKey;
    std::string title;
    std::string content;
    int sortOrder = 0;
};

struct GameDatabaseResult
{
    bool databaseAvailable = false;
    bool databaseCreated = false;
    bool importedGameList = false;
    std::size_t importedRecords = 0;
    std::size_t matchedGames = 0;
    std::vector<std::string> unmatchedRomFilenames;
    std::string message;

    // Beta 4 -> Beta 5 migration state (also useful to the migration tests).
    bool migrated = false;
    bool migrationBackupCreated = false;
    std::size_t catalogueRowsInserted = 0;
    std::size_t catalogueRowsUpdated = 0;
    std::string migrationMessage;
};

// Read-only identity pair for the main preservation catalogue. Used by My
// Collection to store/resolve an optional reference without ever writing to
// o2em-ng.db. rom_filename remains the stable key; the id is a convenience.
struct GameIdentity
{
    long long id = 0;
    std::string romFilename;
};

// Which metadata columns the editor actually changed. Untouched columns must
// keep their stored value so opening/saving the editor never creates a new
// override by itself. ROM Edition is a separate user catalogue field, not a
// console-compatibility rule.
struct ConsoleMetadataWrite
{
    bool writeVideopacPlus = false;
    int videopacPlus = -1;
    bool writeG7000 = false;
    int g7000 = -1;
    bool writeG7400 = false;
    int g7400 = -1;
    bool writePlusGraphics = false;
    int plusGraphics = -1;
    bool writeRomEdition = false;
    int romEdition = -1;
    bool writeRegionOverride = false;
    int regionOverride = 0;
};

class GameDatabase
{
public:
    explicit GameDatabase(const std::filesystem::path& basePath = {});

    void SetBasePath(const std::filesystem::path& basePath);
    const std::filesystem::path& BasePath() const noexcept;
    std::filesystem::path DatabasePath() const;

    GameDatabaseResult InitializeAndPopulate(GameLibrary& library) const;
    bool SetFavorite(const std::string& romFilename, bool favorite) const;
    bool RecordLaunch(const std::string& romFilename, std::time_t when) const;

    // Saves user-owned metadata fields. These columns are deliberately kept
    // separate from imported data so Gamelist refreshes never overwrite edits.
    // consoleWrite controls the four console-compatibility columns plus the
    // ROM-edition override: a column is only updated when the user actually
    // changed that field.
    bool SaveUserMetadata(const GameInfo& game,
        const ConsoleMetadataWrite& consoleWrite) const;
    // Read-only export of every saved console-compatibility override, keyed by
    // the stable rom_filename. Used to carry verified corrections into the
    // catalogue shipped with a later release.
    std::size_t ExportConsoleMetadataOverrides(
        const std::filesystem::path& outputPath) const;
    bool RenameRomFilename(const std::string& oldFilename, const std::string& newFilename) const;
    bool ClearUserMetadata(const std::string& romFilename) const;
    bool DeleteGameRecord(const std::string& romFilename) const;

    // Manual "DELETE GAME DATA" support: persistently hides one exact
    // catalogue entry (by its exact ROM filename key, including any "+")
    // from catalogue seeding and from the permanent Game Library, without
    // touching ROM files or media.
    bool SuppressCatalogEntry(const std::string& romFilename) const;
    bool IsCatalogEntrySuppressed(const std::string& romFilename) const;
    std::vector<std::string> LoadSuppressedCatalogEntries() const;

    bool InitializeProjectPages() const;
    std::vector<ProjectPage> LoadProjectPages() const;
    bool SaveProjectPage(const ProjectPage& page) const;

    // READ-ONLY: returns (id, rom_filename) for every game row. My Collection
    // uses this to link to the main catalogue and to reuse its metadata/box
    // art. This never modifies o2em-ng.db.
    std::vector<GameIdentity> LoadGameIdentityMap() const;

private:
    std::filesystem::path basePath_;
};
