#include "game_database.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <ctime>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../library/game_info.h"
#include "../library/game_library.h"

namespace
{
    struct sqlite3;
    struct sqlite3_stmt;
    struct sqlite3_backup;
    using sqlite3_int64 = long long;
    using sqlite3_destructor_type = void(__cdecl*)(void*);

    constexpr int SQLITE_OK = 0;
    constexpr int SQLITE_ROW = 100;
    constexpr int SQLITE_DONE = 101;
    constexpr int SQLITE_OPEN_READONLY = 0x00000001;
    constexpr int SQLITE_OPEN_READWRITE = 0x00000002;
    constexpr int SQLITE_OPEN_CREATE = 0x00000004;
    const sqlite3_destructor_type SQLITE_TRANSIENT =
        reinterpret_cast<sqlite3_destructor_type>(-1);

    class WinSQLite
    {
    public:
        using OpenV2 = int(__cdecl*)(const char*, sqlite3**, int, const char*);
        using Close = int(__cdecl*)(sqlite3*);
        using Exec = int(__cdecl*)(sqlite3*, const char*, int(__cdecl*)(void*, int, char**, char**), void*, char**);
        using Free = void(__cdecl*)(void*);
        using PrepareV2 = int(__cdecl*)(sqlite3*, const char*, int, sqlite3_stmt**, const char**);
        using Step = int(__cdecl*)(sqlite3_stmt*);
        using Finalize = int(__cdecl*)(sqlite3_stmt*);
        using BindText = int(__cdecl*)(sqlite3_stmt*, int, const char*, int, sqlite3_destructor_type);
        using BindInt = int(__cdecl*)(sqlite3_stmt*, int, int);
        using ColumnText = const unsigned char*(__cdecl*)(sqlite3_stmt*, int);
        using ColumnInt = int(__cdecl*)(sqlite3_stmt*, int);
        using Reset = int(__cdecl*)(sqlite3_stmt*);
        using ClearBindings = int(__cdecl*)(sqlite3_stmt*);
        using ErrMsg = const char*(__cdecl*)(sqlite3*);
        using BackupInit = sqlite3_backup*(__cdecl*)(sqlite3*, const char*, sqlite3*, const char*);
        using BackupStep = int(__cdecl*)(sqlite3_backup*, int);
        using BackupFinish = int(__cdecl*)(sqlite3_backup*);

        WinSQLite()
        {
            module_ = LoadLibraryW(L"winsqlite3.dll");
            if (!module_)
                return;

            openV2 = Load<OpenV2>("sqlite3_open_v2");
            close = Load<Close>("sqlite3_close");
            exec = Load<Exec>("sqlite3_exec");
            freeMemory = Load<Free>("sqlite3_free");
            prepareV2 = Load<PrepareV2>("sqlite3_prepare_v2");
            step = Load<Step>("sqlite3_step");
            finalize = Load<Finalize>("sqlite3_finalize");
            bindText = Load<BindText>("sqlite3_bind_text");
            bindInt = Load<BindInt>("sqlite3_bind_int");
            columnText = Load<ColumnText>("sqlite3_column_text");
            columnInt = Load<ColumnInt>("sqlite3_column_int");
            reset = Load<Reset>("sqlite3_reset");
            clearBindings = Load<ClearBindings>("sqlite3_clear_bindings");
            errMsg = Load<ErrMsg>("sqlite3_errmsg");
            backupInit = Load<BackupInit>("sqlite3_backup_init");
            backupStep = Load<BackupStep>("sqlite3_backup_step");
            backupFinish = Load<BackupFinish>("sqlite3_backup_finish");

            available_ = openV2 && close && exec && freeMemory && prepareV2 &&
                step && finalize && bindText && bindInt && columnText &&
                columnInt && reset && clearBindings && errMsg;
        }

        ~WinSQLite()
        {
            if (module_)
                FreeLibrary(module_);
        }

        WinSQLite(const WinSQLite&) = delete;
        WinSQLite& operator=(const WinSQLite&) = delete;

        bool Available() const noexcept { return available_; }

        OpenV2 openV2 = nullptr;
        Close close = nullptr;
        Exec exec = nullptr;
        Free freeMemory = nullptr;
        PrepareV2 prepareV2 = nullptr;
        Step step = nullptr;
        Finalize finalize = nullptr;
        BindText bindText = nullptr;
        BindInt bindInt = nullptr;
        ColumnText columnText = nullptr;
        ColumnInt columnInt = nullptr;
        Reset reset = nullptr;
        ClearBindings clearBindings = nullptr;
        ErrMsg errMsg = nullptr;
        BackupInit backupInit = nullptr;
        BackupStep backupStep = nullptr;
        BackupFinish backupFinish = nullptr;

    private:
        template<typename T>
        T Load(const char* name)
        {
            return reinterpret_cast<T>(GetProcAddress(module_, name));
        }

        HMODULE module_ = nullptr;
        bool available_ = false;
    };

    class DatabaseHandle
    {
    public:
        explicit DatabaseHandle(const WinSQLite& api) : api_(api) {}
        ~DatabaseHandle() { if (db_) api_.close(db_); }
        sqlite3** Address() noexcept { return &db_; }
        sqlite3* Get() const noexcept { return db_; }
    private:
        const WinSQLite& api_;
        sqlite3* db_ = nullptr;
    };

    class Statement
    {
    public:
        Statement(const WinSQLite& api, sqlite3* db, const char* sql)
            : api_(api)
        {
            if (api_.prepareV2(db, sql, -1, &statement_, nullptr) != SQLITE_OK)
                statement_ = nullptr;
        }
        ~Statement() { if (statement_) api_.finalize(statement_); }
        sqlite3_stmt* Get() const noexcept { return statement_; }
        explicit operator bool() const noexcept { return statement_ != nullptr; }
    private:
        const WinSQLite& api_;
        sqlite3_stmt* statement_ = nullptr;
    };

    struct ImportedRecord
    {
        std::string filename;
        std::string title;
        std::string notes;
        std::string category;
        int plusVersion = 0;
        int prototype = 0;
        int unreleased = 0;
        int alternate = 0;
        int hack = 0;
        int fixed = 0;
    };

    std::string Trim(const std::string& value)
    {
        const auto first = std::find_if_not(value.begin(), value.end(),
            [](unsigned char c) { return std::isspace(c) != 0; });
        if (first == value.end())
            return {};
        const auto last = std::find_if_not(value.rbegin(), value.rend(),
            [](unsigned char c) { return std::isspace(c) != 0; }).base();
        return std::string(first, last);
    }

    std::string ToLower(std::string value)
    {
        std::transform(value.begin(), value.end(), value.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return value;
    }

    bool ContainsInsensitive(const std::string& text, const std::string& token)
    {
        return ToLower(text).find(ToLower(token)) != std::string::npos;
    }

    std::string CategoryFromFilename(const std::string& filename)
    {
        const std::string lower = ToLower(filename);
        if (lower.rfind("vp_", 0) == 0) return "Videopac";
        if (lower.rfind("o2_", 0) == 0) return "Odyssey2";
        if (lower.rfind("jo_", 0) == 0) return "Jopac";
        if (lower.rfind("pb_", 0) == 0) return "Parker Brothers";
        if (lower.rfind("im_", 0) == 0) return "Imagic";
        if (lower.rfind("pr_", 0) == 0) return "Prototype";
        if (lower.rfind("new_", 0) == 0) return "Homebrew";
        if (lower.rfind("mod_", 0) == 0) return "Modified";
        if (lower.rfind("br_", 0) == 0) return "Brazilian";
        if (lower.rfind("pal_", 0) == 0) return "PAL";
        if (lower.rfind("ntsc_", 0) == 0) return "NTSC";
        if (lower.rfind("bios_", 0) == 0) return "BIOS";
        return "Other";
    }

    std::vector<ImportedRecord> ParseGameList(const std::filesystem::path& path)
    {
        std::ifstream file(path, std::ios::binary);
        std::vector<ImportedRecord> records;
        if (!file)
            return records;

        std::string line;
        while (std::getline(file, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            const std::string trimmed = Trim(line);
            if (trimmed.empty() || trimmed.rfind("GAME LIST:", 0) == 0)
                continue;

            const std::size_t binPosition = ToLower(trimmed).find(".bin");
            if (binPosition == std::string::npos)
                continue;

            ImportedRecord record;
            record.filename = Trim(trimmed.substr(0, binPosition + 4));
            std::string remainder = Trim(trimmed.substr(binPosition + 4));

            // Entries without a title are still useful database records.
            record.title = remainder;
            record.notes.clear();

            const std::size_t noteStart = remainder.find("  ");
            if (noteStart != std::string::npos)
            {
                record.title = Trim(remainder.substr(0, noteStart));
                record.notes = Trim(remainder.substr(noteStart));
            }

            if (record.title.empty())
                record.title = std::filesystem::path(record.filename).stem().string();

            record.category = CategoryFromFilename(record.filename);
            const std::string flags = ToLower(record.filename + " " + remainder);
            record.plusVersion = flags.find("_pl") != std::string::npos ||
                flags.find("plus version") != std::string::npos ||
                flags.find(" +") != std::string::npos;
            record.prototype = record.category == "Prototype" ||
                flags.find("prototype") != std::string::npos ||
                flags.find(" proto") != std::string::npos;
            record.unreleased = flags.find("unreleased") != std::string::npos;
            record.alternate = flags.find("alt") != std::string::npos ||
                flags.find("alternate") != std::string::npos;
            record.hack = flags.find("hack") != std::string::npos ||
                flags.find("modified") != std::string::npos;
            record.fixed = flags.find("fix") != std::string::npos ||
                flags.find("bug fixed") != std::string::npos;

            records.push_back(std::move(record));
        }
        return records;
    }

    bool Execute(const WinSQLite& api, sqlite3* db, const char* sql, std::string& error)
    {
        char* message = nullptr;
        const int result = api.exec(db, sql, nullptr, nullptr, &message);
        if (result == SQLITE_OK)
            return true;

        error = message ? message : api.errMsg(db);
        if (message)
            api.freeMemory(message);
        return false;
    }

    std::filesystem::path FindGameList(const std::filesystem::path& basePath)
    {
        // During development the executable normally runs from x64/Debug or
        // x64/Release while GAMEDATA lives in the project root. Search the
        // runtime folder and a few parent folders so both layouts work.
        std::filesystem::path root = basePath;
        std::error_code error;
        for (int level = 0; level < 5 && !root.empty(); ++level)
        {
            const std::filesystem::path candidates[] = {
                root / "GAMEDATA" / "Gamelist.txt",
                root / "GAMEDATA" / "GameList.txt",
                root / "Gamelist.txt",
                root / "GameList.txt",
                root / "Gamelist(2).txt"
            };

            for (const auto& candidate : candidates)
            {
                if (std::filesystem::is_regular_file(candidate, error) && !error)
                    return candidate;
                error.clear();
            }

            const std::filesystem::path parent = root.parent_path();
            if (parent == root)
                break;
            root = parent;
        }
        return {};
    }

    bool BindText(const WinSQLite& api, sqlite3_stmt* statement, int index, const std::string& text)
    {
        return api.bindText(statement, index, text.c_str(),
            static_cast<int>(text.size()), SQLITE_TRANSIENT) == SQLITE_OK;
    }

    std::string ColumnString(const WinSQLite& api, sqlite3_stmt* statement, int column)
    {
        const unsigned char* text = api.columnText(statement, column);
        return text ? reinterpret_cast<const char*>(text) : std::string{};
    }

    std::string AppendFlag(std::string text, const char* flag)
    {
        if (!text.empty())
            text += " | ";
        text += flag;
        return text;
    }

    bool ReadUserVersion(const WinSQLite& api, const std::filesystem::path& path,
                         int& version)
    {
        DatabaseHandle handle(api);
        const std::string pathString = path.string();
        if (api.openV2(pathString.c_str(), handle.Address(),
                       SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK)
            return false;
        Statement statement(api, handle.Get(), "PRAGMA user_version;");
        if (!statement) return false;
        if (api.step(statement.Get()) != SQLITE_ROW) return false;
        version = api.columnInt(statement.Get(), 0);
        return true;
    }

    bool BackupDatabase(const WinSQLite& api, const std::filesystem::path& source,
                        const std::filesystem::path& destination)
    {
        if (!api.openV2 || !api.close || !api.backupInit || !api.backupStep ||
            !api.backupFinish)
            return false;
        DatabaseHandle sourceHandle(api);
        DatabaseHandle destinationHandle(api);
        const std::string sourceString = source.string();
        const std::string destinationString = destination.string();
        if (api.openV2(sourceString.c_str(), sourceHandle.Address(),
                       SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK)
            return false;
        if (api.openV2(destinationString.c_str(), destinationHandle.Address(),
                       SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) !=
            SQLITE_OK)
            return false;
        sqlite3_backup* backup = api.backupInit(destinationHandle.Get(), "main",
                                                sourceHandle.Get(), "main");
        if (!backup) return false;
        const int step = api.backupStep(backup, -1);
        api.backupFinish(backup);
        return step == SQLITE_DONE;
    }

    std::filesystem::path UniqueBackupPath(const std::filesystem::path& folder,
                                           const std::string& stem)
    {
        std::time_t now = std::time(nullptr);
        std::tm local{};
        localtime_s(&local, &now);
        char stamp[32] = {};
        std::strftime(stamp, sizeof(stamp), "%Y%m%d-%H%M%S", &local);
        std::filesystem::path candidate =
            folder / (stem + ".pre-v5.0.0-" + stamp + ".db");
        int suffix = 1;
        while (std::filesystem::exists(candidate))
        {
            candidate = folder / (stem + ".pre-v5.0.0-" + stamp + "-" +
                                  std::to_string(suffix++) + ".db");
        }
        return candidate;
    }

    bool CreateMigrationBackups(const WinSQLite& api,
                                const std::filesystem::path& basePath,
                                const std::filesystem::path& mainDatabase,
                                std::string& message)
    {
        const std::filesystem::path backupFolder =
            basePath / "GAMEDATA" / "Backups";
        std::error_code error;
        std::filesystem::create_directories(backupFolder, error);
        if (error)
        {
            message = "Could not create migration backup folder: " +
                      error.message();
            return false;
        }

        const std::filesystem::path mainBackup =
            UniqueBackupPath(backupFolder, "o2em-ng");
        if (!BackupDatabase(api, mainDatabase, mainBackup))
        {
            message = "Could not back up o2em-ng.db; migration aborted.";
            return false;
        }

        const std::filesystem::path collectionDatabase =
            basePath / "GAMEDATA" / "mycollection.db";
        if (std::filesystem::exists(collectionDatabase, error))
        {
            const std::filesystem::path collectionBackup =
                UniqueBackupPath(backupFolder, "mycollection");
            if (!BackupDatabase(api, collectionDatabase, collectionBackup))
            {
                message = "Could not back up mycollection.db; migration aborted.";
                return false;
            }
        }
        return true;
    }

    struct CatalogueMergeReport
    {
        std::size_t inserted = 0;
        std::size_t updated = 0;
    };

    bool MergeCatalogueSeed(const WinSQLite& api, sqlite3* userDatabase,
                            const std::filesystem::path& cataloguePath,
                            const std::unordered_map<std::string, bool>& suppressed,
                            CatalogueMergeReport& report, std::string& error)
    {
        std::error_code fsError;
        if (!std::filesystem::is_regular_file(cataloguePath, fsError))
            return true; // No packaged catalogue resource; nothing to merge.

        DatabaseHandle catalogue(api);
        const std::string catalogueString = cataloguePath.string();
        if (api.openV2(catalogueString.c_str(), catalogue.Address(),
                       SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK)
        {
            error = "Could not open Beta 5 catalogue resource.";
            return false;
        }

        Statement select(api, catalogue.Get(),
            "SELECT rom_filename,title,notes,category,plus_version,prototype,"
            "unreleased,alternate,hack,fixed,user_title,year,publisher,"
            "developer,genre,players,controls,voice_module,videopac_plus_text,"
            "rating,short_description,user_description,trivia,manual_path,"
            "user_catalog_id FROM games;");
        if (!select)
        {
            error = "Could not read Beta 5 catalogue resource.";
            return false;
        }

        Statement exists(api, userDatabase,
            "SELECT 1 FROM games WHERE rom_filename=? COLLATE NOCASE LIMIT 1;");
        Statement upsert(api, userDatabase,
            "INSERT INTO games("
            "rom_filename,title,notes,category,plus_version,prototype,"
            "unreleased,alternate,hack,fixed,user_title,year,publisher,"
            "developer,genre,players,controls,voice_module,videopac_plus_text,"
            "rating,short_description,user_description,trivia,manual_path,"
            "user_catalog_id) VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?) "
            "ON CONFLICT(rom_filename) DO UPDATE SET "
            "title=excluded.title,notes=excluded.notes,category=excluded.category,"
            "plus_version=excluded.plus_version,prototype=excluded.prototype,"
            "unreleased=excluded.unreleased,alternate=excluded.alternate,"
            "hack=excluded.hack,fixed=excluded.fixed,"
            "year=CASE WHEN games.year='' THEN excluded.year ELSE games.year END,"
            "publisher=CASE WHEN games.publisher='' THEN excluded.publisher ELSE games.publisher END,"
            "developer=CASE WHEN games.developer='' THEN excluded.developer ELSE games.developer END,"
            "genre=CASE WHEN games.genre='' THEN excluded.genre ELSE games.genre END,"
            "players=CASE WHEN games.players='' THEN excluded.players ELSE games.players END,"
            "controls=CASE WHEN games.controls='' THEN excluded.controls ELSE games.controls END,"
            "voice_module=CASE WHEN games.voice_module='' THEN excluded.voice_module ELSE games.voice_module END,"
            "videopac_plus_text=CASE WHEN games.videopac_plus_text='' THEN excluded.videopac_plus_text ELSE games.videopac_plus_text END,"
            "short_description=CASE WHEN games.short_description='' THEN excluded.short_description ELSE games.short_description END,"
            "trivia=CASE WHEN games.trivia='' THEN excluded.trivia ELSE games.trivia END;");
        if (!exists || !upsert)
        {
            error = "Could not prepare Beta 5 catalogue merge.";
            return false;
        }

        while (api.step(select.Get()) == SQLITE_ROW)
        {
            const std::string romFilename = ColumnString(api, select.Get(), 0);
            if (romFilename.empty()) continue;
            std::string key = romFilename;
            std::transform(key.begin(), key.end(), key.begin(),
                [](unsigned char character)
                {
                    return static_cast<char>(std::tolower(character));
                });

            bool rowExists = false;
            BindText(api, exists.Get(), 1, romFilename);
            if (api.step(exists.Get()) == SQLITE_ROW) rowExists = true;
            api.reset(exists.Get());
            api.clearBindings(exists.Get());
            if (!rowExists && suppressed.find(key) != suppressed.end())
                continue;

            BindText(api, upsert.Get(), 1, romFilename);
            BindText(api, upsert.Get(), 2, ColumnString(api, select.Get(), 1));  // title
            BindText(api, upsert.Get(), 3, ColumnString(api, select.Get(), 2));  // notes
            BindText(api, upsert.Get(), 4, ColumnString(api, select.Get(), 3));  // category
            api.bindInt(upsert.Get(), 5, api.columnInt(select.Get(), 4));        // plus_version
            api.bindInt(upsert.Get(), 6, api.columnInt(select.Get(), 5));        // prototype
            api.bindInt(upsert.Get(), 7, api.columnInt(select.Get(), 6));        // unreleased
            api.bindInt(upsert.Get(), 8, api.columnInt(select.Get(), 7));        // alternate
            api.bindInt(upsert.Get(), 9, api.columnInt(select.Get(), 8));        // hack
            api.bindInt(upsert.Get(), 10, api.columnInt(select.Get(), 9));       // fixed
            BindText(api, upsert.Get(), 11, ColumnString(api, select.Get(), 10)); // user_title
            BindText(api, upsert.Get(), 12, ColumnString(api, select.Get(), 11)); // year
            BindText(api, upsert.Get(), 13, ColumnString(api, select.Get(), 12)); // publisher
            BindText(api, upsert.Get(), 14, ColumnString(api, select.Get(), 13)); // developer
            BindText(api, upsert.Get(), 15, ColumnString(api, select.Get(), 14)); // genre
            BindText(api, upsert.Get(), 16, ColumnString(api, select.Get(), 15)); // players
            BindText(api, upsert.Get(), 17, ColumnString(api, select.Get(), 16)); // controls
            BindText(api, upsert.Get(), 18, ColumnString(api, select.Get(), 17)); // voice_module
            BindText(api, upsert.Get(), 19, ColumnString(api, select.Get(), 18)); // videopac_plus_text
            BindText(api, upsert.Get(), 20, ColumnString(api, select.Get(), 19)); // rating
            BindText(api, upsert.Get(), 21, ColumnString(api, select.Get(), 20)); // short_description
            BindText(api, upsert.Get(), 22, ColumnString(api, select.Get(), 21)); // user_description
            BindText(api, upsert.Get(), 23, ColumnString(api, select.Get(), 22)); // trivia
            BindText(api, upsert.Get(), 24, ColumnString(api, select.Get(), 23)); // manual_path
            BindText(api, upsert.Get(), 25, ColumnString(api, select.Get(), 24)); // user_catalog_id

            if (api.step(upsert.Get()) != SQLITE_DONE)
            {
                error = "Beta 5 catalogue merge failed while writing " + romFilename;
                api.reset(upsert.Get());
                api.clearBindings(upsert.Get());
                return false;
            }
            if (rowExists) ++report.updated;
            else ++report.inserted;
            api.reset(upsert.Get());
            api.clearBindings(upsert.Get());
        }

        std::string ignored;
        if (!Execute(api, userDatabase,
                     "UPDATE games SET videopac_plus_text='Yes' "
                     "WHERE rom_filename='vp_60.bin' COLLATE NOCASE;", ignored))
        {
            error = "Could not apply vp_60 Beta 5 correction.";
            return false;
        }
        return true;
    }
}

GameDatabase::GameDatabase(const std::filesystem::path& basePath)
{
    SetBasePath(basePath);
}

void GameDatabase::SetBasePath(const std::filesystem::path& basePath)
{
    basePath_ = basePath.empty() ? std::filesystem::current_path() : basePath;
}

const std::filesystem::path& GameDatabase::BasePath() const noexcept
{
    return basePath_;
}

std::filesystem::path GameDatabase::DatabasePath() const
{
    return basePath_ / "GAMEDATA" / "o2em-ng.db";
}

GameDatabaseResult GameDatabase::InitializeAndPopulate(GameLibrary& library) const
{
    GameDatabaseResult result;
    WinSQLite api;
    if (!api.Available())
    {
        result.message = "winsqlite3.dll could not be loaded.";
        return result;
    }
    result.databaseAvailable = true;

    std::error_code fsError;
    std::filesystem::create_directories(DatabasePath().parent_path(), fsError);

    const std::filesystem::path databasePath = DatabasePath();
    const bool existed = std::filesystem::exists(databasePath, fsError);
    const std::string databasePathString = databasePath.string();

    int userVersion = 0;
    bool needsMigration = false;
    if (existed)
    {
        if (!ReadUserVersion(api, databasePath, userVersion))
        {
            result.message = "Could not read the database schema version.";
            return result;
        }
        needsMigration = userVersion < 5;
        if (needsMigration)
        {
            if (!CreateMigrationBackups(api, basePath_, databasePath,
                                        result.migrationMessage))
            {
                result.message = "Beta 5 migration aborted: " +
                                 result.migrationMessage;
                return result;
            }
            result.migrationBackupCreated = true;
            result.migrated = true;
        }
    }

    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK)
    {
        result.message = "Could not open the game database.";
        return result;
    }
    result.databaseCreated = !existed;

    std::string error;
    const char* schema =
        "PRAGMA journal_mode=WAL;"
        "CREATE TABLE IF NOT EXISTS games ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "rom_filename TEXT NOT NULL UNIQUE COLLATE NOCASE,"
        "title TEXT NOT NULL DEFAULT '',"
        "notes TEXT NOT NULL DEFAULT '',"
        "category TEXT NOT NULL DEFAULT '',"
        "plus_version INTEGER NOT NULL DEFAULT 0,"
        "prototype INTEGER NOT NULL DEFAULT 0,"
        "unreleased INTEGER NOT NULL DEFAULT 0,"
        "alternate INTEGER NOT NULL DEFAULT 0,"
        "hack INTEGER NOT NULL DEFAULT 0,"
        "fixed INTEGER NOT NULL DEFAULT 0,"
        "favorite INTEGER NOT NULL DEFAULT 0,"
        "play_count INTEGER NOT NULL DEFAULT 0,"
        "last_played INTEGER NOT NULL DEFAULT 0,"
        "user_title TEXT NOT NULL DEFAULT '',"
        "year TEXT NOT NULL DEFAULT '',"
        "publisher TEXT NOT NULL DEFAULT '',"
        "developer TEXT NOT NULL DEFAULT '',"
        "genre TEXT NOT NULL DEFAULT '',"
        "players TEXT NOT NULL DEFAULT '',"
        "controls TEXT NOT NULL DEFAULT '',"
        "voice_module TEXT NOT NULL DEFAULT '',"
        "videopac_plus_text TEXT NOT NULL DEFAULT '',"
        "rating TEXT NOT NULL DEFAULT '',"
        "short_description TEXT NOT NULL DEFAULT '',"
        "user_description TEXT NOT NULL DEFAULT '',"
        "trivia TEXT NOT NULL DEFAULT '',"
        "manual_path TEXT NOT NULL DEFAULT '',"
        "user_catalog_id TEXT NOT NULL DEFAULT '',"
        "user_rating INTEGER NOT NULL DEFAULT 0,"
        "user_videopac_plus INTEGER NOT NULL DEFAULT -1,"
        "user_g7000_compatible INTEGER NOT NULL DEFAULT -1,"
        "user_g7400_compatible INTEGER NOT NULL DEFAULT -1,"
        "user_plus_graphics INTEGER NOT NULL DEFAULT -1,"
        "user_rom_edition INTEGER NOT NULL DEFAULT -1,"
        "user_region_override INTEGER NOT NULL DEFAULT 0"
        ");"
        "CREATE INDEX IF NOT EXISTS idx_games_filename ON games(rom_filename);";

    if (!Execute(api, handle.Get(), schema, error))
    {
        result.message = "Database schema error: " + error;
        return result;
    }

    const char* migrations[] = {
        "ALTER TABLE games ADD COLUMN user_title TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN year TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN publisher TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN developer TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN genre TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN players TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN controls TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN voice_module TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN videopac_plus_text TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN rating TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN short_description TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN user_description TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN trivia TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN manual_path TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN user_catalog_id TEXT NOT NULL DEFAULT '';",
        "ALTER TABLE games ADD COLUMN user_rating INTEGER NOT NULL DEFAULT 0;",
        "ALTER TABLE games ADD COLUMN user_videopac_plus INTEGER NOT NULL DEFAULT -1;",
        "ALTER TABLE games ADD COLUMN user_g7000_compatible INTEGER NOT NULL DEFAULT -1;",
        "ALTER TABLE games ADD COLUMN user_g7400_compatible INTEGER NOT NULL DEFAULT -1;",
        "ALTER TABLE games ADD COLUMN user_plus_graphics INTEGER NOT NULL DEFAULT -1;",
        "ALTER TABLE games ADD COLUMN user_rom_edition INTEGER NOT NULL DEFAULT -1;",
        "ALTER TABLE games ADD COLUMN user_region_override INTEGER NOT NULL DEFAULT 0;"
    };
    for (const char* migration : migrations)
    {
        std::string ignored;
        Execute(api, handle.Get(), migration, ignored);
    }

    // Import or refresh the master list on every startup. UPSERT updates
    // descriptive fields while preserving local state such as favorites,
    // play count and last played.
    const std::filesystem::path gameList = FindGameList(basePath_);
    const std::vector<ImportedRecord> records = ParseGameList(gameList);

    if (!records.empty())
    {
        if (!Execute(api, handle.Get(), "BEGIN IMMEDIATE TRANSACTION;", error))
        {
            result.message = "Could not begin database import: " + error;
            return result;
        }

        Statement upsert(api, handle.Get(),
            "INSERT INTO games("
            "rom_filename,title,notes,category,plus_version,prototype,"
            "unreleased,alternate,hack,fixed) VALUES(?,?,?,?,?,?,?,?,?,?) "
            "ON CONFLICT(rom_filename) DO UPDATE SET "
            "title=excluded.title,notes=excluded.notes,category=excluded.category,"
            "plus_version=excluded.plus_version,prototype=excluded.prototype,"
            "unreleased=excluded.unreleased,alternate=excluded.alternate,"
            "hack=excluded.hack,fixed=excluded.fixed;");

        if (!upsert)
        {
            Execute(api, handle.Get(), "ROLLBACK;", error);
            result.message = "Could not prepare database import.";
            return result;
        }

        bool importFailed = false;
        for (const ImportedRecord& record : records)
        {
            BindText(api, upsert.Get(), 1, record.filename);
            BindText(api, upsert.Get(), 2, record.title);
            BindText(api, upsert.Get(), 3, record.notes);
            BindText(api, upsert.Get(), 4, record.category);
            api.bindInt(upsert.Get(), 5, record.plusVersion);
            api.bindInt(upsert.Get(), 6, record.prototype);
            api.bindInt(upsert.Get(), 7, record.unreleased);
            api.bindInt(upsert.Get(), 8, record.alternate);
            api.bindInt(upsert.Get(), 9, record.hack);
            api.bindInt(upsert.Get(), 10, record.fixed);

            if (api.step(upsert.Get()) == SQLITE_DONE)
                ++result.importedRecords;
            else
                importFailed = true;

            api.reset(upsert.Get());
            api.clearBindings(upsert.Get());
        }

        if (importFailed || !Execute(api, handle.Get(), "COMMIT;", error))
        {
            Execute(api, handle.Get(), "ROLLBACK;", error);
            result.message = "Database import failed: " + error;
            return result;
        }
        result.importedGameList = true;
    }

    // Patch 0022: Gamelist.txt is the master catalogue, while LoadRoms()
    // only creates entries for ROM files that are already installed. Add
    // missing official catalogue entries here so a clean installation has
    // selectable games and can import its first ROM. Existing ROM-backed
    // entries remain authoritative and are never duplicated.
    std::unordered_map<std::string, bool> libraryFilenames;
    std::unordered_map<std::string, bool> libraryCatalogIds;
    for (const GameInfo& game : library.Games())
    {
        std::string key = game.filename;
        std::transform(key.begin(), key.end(), key.begin(),
            [](unsigned char character)
            {
                return static_cast<char>(std::tolower(character));
            });
        libraryFilenames[key] = true;
        // Patch 0031: catalogue identity includes the '+' variant. Track
        // both the stored ID and the ID derived from the filename so
        // preservation spellings (vp_55_12.bin) of an already-present
        // identity (vp_55+.bin) do not seed a duplicate entry.
        if (!game.catalogId.empty())
            libraryCatalogIds[game.catalogId] = true;
        const std::string filenameId =
            ParseVideopacCatalogIdFromFilename(game.filename);
        if (!filenameId.empty())
            libraryCatalogIds[filenameId] = true;
    }

    // Patch 0031: entries removed via manual DELETE GAME DATA must stay
    // removed; skip suppressed catalogue filenames while seeding.
    const std::vector<std::string> suppressed = LoadSuppressedCatalogEntries();
    std::unordered_map<std::string, bool> suppressedKeys;
    for (const std::string& filename : suppressed)
    {
        std::string key = filename;
        std::transform(key.begin(), key.end(), key.begin(),
            [](unsigned char character)
            {
                return static_cast<char>(std::tolower(character));
            });
        suppressedKeys[key] = true;
    }

    // Merge the system-owned Beta 5 catalogue into the user's existing
    // database. Personal fields (favorites, ratings, play history, user
    // metadata and suppression choices) are never updated here.
    const std::filesystem::path cataloguePath =
        DatabasePath().parent_path() / "catalogue.db";
    CatalogueMergeReport mergeReport;
    std::string mergeError;
    if (!Execute(api, handle.Get(), "BEGIN IMMEDIATE TRANSACTION;", error))
    {
        result.message = "Could not begin Beta 5 catalogue merge: " + error;
        return result;
    }
    if (!MergeCatalogueSeed(api, handle.Get(), cataloguePath, suppressedKeys,
                            mergeReport, mergeError))
    {
        Execute(api, handle.Get(), "ROLLBACK;", error);
        result.message = "Beta 5 catalogue merge failed: " + mergeError;
        return result;
    }
    if ((!existed || userVersion < 5) &&
        !Execute(api, handle.Get(), "PRAGMA user_version=5;", error))
    {
        Execute(api, handle.Get(), "ROLLBACK;", error);
        result.message = "Could not set Beta 5 schema version: " + error;
        return result;
    }
    if (!Execute(api, handle.Get(), "COMMIT;", error))
    {
        Execute(api, handle.Get(), "ROLLBACK;", error);
        result.message = "Could not commit Beta 5 catalogue merge: " + error;
        return result;
    }
    result.catalogueRowsInserted = mergeReport.inserted;
    result.catalogueRowsUpdated = mergeReport.updated;

    for (const ImportedRecord& record : records)
    {
        const RomClassification classification =
            ClassifyRom(std::filesystem::path(record.filename));
        if (!classification.official)
            continue;

        std::string key = record.filename;
        std::transform(key.begin(), key.end(), key.begin(),
            [](unsigned char character)
            {
                return static_cast<char>(std::tolower(character));
            });
        if (libraryFilenames.find(key) != libraryFilenames.end())
            continue;
        if (suppressedKeys.find(key) != suppressedKeys.end())
            continue;

        GameInfo game;
        game.filename = record.filename;
        game.title = record.title.empty() ? record.filename : record.title;
        game.sortTitle = game.title;
        // record.category is a catalogue classification, not a game genre.
        // Leave genre empty; it is filled only when a verified database or
        // metadata value exists.
        game.description = record.notes;
        game.videopacNumber = ParseVideopacNumberFromFilename(record.filename);
        game.catalogId = ParseVideopacCatalogIdFromFilename(record.filename);
        // Identity merge: if the same catalogue identity (including '+')
        // is already present (e.g. installed vp_55+.bin), keep ONE entry.
        if (!game.catalogId.empty() &&
            libraryCatalogIds.find(game.catalogId) != libraryCatalogIds.end())
            continue;
        const bool plusRecord = record.plusVersion != 0 ||
            (!game.catalogId.empty() && game.catalogId.back() == '+');
        game.videopacPlusState = plusRecord ? 1 : 0;
        game.videopacPlus = plusRecord ? "Yes" : "No";
        game.rom.name = game.title;
        game.rom.info = classification;
        // romPath and rom.path deliberately stay empty until import succeeds.

        library.Add(game);
        libraryFilenames[key] = true;
        if (!game.catalogId.empty())
            libraryCatalogIds[game.catalogId] = true;
    }

    // Patch 0024: every installed ROM owns a database row, including
    // homebrew, prototypes and completely unknown filenames. The filename
    // stem is only the initial editable title; catalogue/user data can replace it.
    Statement ensureRom(api, handle.Get(),
        "INSERT OR IGNORE INTO games(rom_filename,title,category) VALUES(?,?,?);");
    if (!ensureRom)
    {
        result.message = "Could not prepare universal ROM database import.";
        return result;
    }
    for (const GameInfo& game : library.Games())
    {
        if (game.filename.empty())
            continue;
        BindText(api, ensureRom.Get(), 1, game.filename);
        BindText(api, ensureRom.Get(), 2, game.title.empty() ? game.filename : game.title);
        BindText(api, ensureRom.Get(), 3, game.genre);
        api.step(ensureRom.Get());
        api.reset(ensureRom.Get());
        api.clearBindings(ensureRom.Get());
    }

    Statement select(api, handle.Get(),
        "SELECT title,notes,category,plus_version,prototype,unreleased,"
        "alternate,hack,fixed,favorite,play_count,last_played,"
        "user_title,year,publisher,developer,genre,players,controls,"
        "voice_module,videopac_plus_text,rating,short_description,"
        "user_description,trivia,manual_path,user_catalog_id,user_rating,"
        "user_videopac_plus,user_g7000_compatible,user_g7400_compatible,"
        "user_plus_graphics,user_rom_edition,id,user_region_override "
        "FROM games WHERE rom_filename=? COLLATE NOCASE;");

    if (!select)
    {
        result.message = "Could not prepare database lookup.";
        return result;
    }

    for (GameInfo& game : library.Games())
    {
        BindText(api, select.Get(), 1, game.filename);
        if (api.step(select.Get()) == SQLITE_ROW)
        {
            const std::string title = ColumnString(api, select.Get(), 0);
            const std::string notes = ColumnString(api, select.Get(), 1);

            if (!title.empty())
            {
                game.title = title;
                game.sortTitle = title;
            }
            // Genre is loaded below only from the games.genre column. The
            // catalogue category must never be copied into the display genre.
            if (game.description.empty() && !notes.empty())
                game.description = notes;

            std::string flags;
            if (api.columnInt(select.Get(), 3)) flags = AppendFlag(flags, "Plus");
            if (api.columnInt(select.Get(), 4)) flags = AppendFlag(flags, "Prototype");
            if (api.columnInt(select.Get(), 5)) flags = AppendFlag(flags, "Unreleased");
            if (api.columnInt(select.Get(), 6)) flags = AppendFlag(flags, "Alternate");
            if (api.columnInt(select.Get(), 7)) flags = AppendFlag(flags, "Hack/Modified");
            if (api.columnInt(select.Get(), 8)) flags = AppendFlag(flags, "Fixed");
            if (!flags.empty())
            {
                if (!game.description.empty())
                    game.description += " | ";
                game.description += flags;
            }

            const std::string userTitle = ColumnString(api, select.Get(), 12);
            if (!userTitle.empty())
            {
                game.title = userTitle;
                game.sortTitle = userTitle;
            }
            const std::string userYear = ColumnString(api, select.Get(), 13);
            const std::string userPublisher = ColumnString(api, select.Get(), 14);
            const std::string userDeveloper = ColumnString(api, select.Get(), 15);
            const std::string userGenre = ColumnString(api, select.Get(), 16);
            const std::string userPlayers = ColumnString(api, select.Get(), 17);
            const std::string userControls = ColumnString(api, select.Get(), 18);
            const std::string userVoiceModule = ColumnString(api, select.Get(), 19);
            const std::string userVideopacPlus = ColumnString(api, select.Get(), 20);
            const std::string userRating = ColumnString(api, select.Get(), 21);
            const std::string userShortDescription = ColumnString(api, select.Get(), 22);
            const std::string userDescription = ColumnString(api, select.Get(), 23);
            const std::string userTrivia = ColumnString(api, select.Get(), 24);

            if (!userYear.empty()) game.year = userYear;
            if (!userPublisher.empty()) game.publisher = userPublisher;
            if (!userDeveloper.empty()) game.developer = userDeveloper;
            if (!userGenre.empty()) game.genre = userGenre;
            if (!userPlayers.empty()) game.players = userPlayers;
            if (!userControls.empty()) game.controls = userControls;
            if (!userVoiceModule.empty()) game.voiceModule = userVoiceModule;
            if (!userVideopacPlus.empty())
            {
                game.videopacPlus = userVideopacPlus;
                std::string lower = userVideopacPlus;
                std::transform(lower.begin(), lower.end(), lower.begin(),
                    [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                if (lower == "yes" || lower == "1" || lower == "true")
                    game.videopacPlusState = 1;
                else if (lower == "no" || lower == "0" || lower == "false")
                    game.videopacPlusState = 0;
            }
            if (!userRating.empty()) game.rating = userRating;
            if (!userShortDescription.empty()) game.shortDescription = userShortDescription;
            if (!userDescription.empty()) game.description = userDescription;
            if (!userTrivia.empty()) game.trivia = userTrivia;
            const std::string manualPath = ColumnString(api, select.Get(), 25);
            if (!manualPath.empty()) game.manual = basePath_ / manualPath;
            const std::string userCatalogId = ColumnString(api, select.Get(), 26);
            game.catalogId = !userCatalogId.empty() ? userCatalogId : ParseVideopacCatalogIdFromFilename(game.filename);
            // Personal rating: tolerate any stored value outside 0..5 by
            // treating it as "not rated" rather than showing a broken UI.
            const int storedUserRating = api.columnInt(select.Get(), 27);
            game.userRating = (storedUserRating >= 0 && storedUserRating <= 5)
                ? storedUserRating : 0;

            // New tri-state console metadata. -1 means "no manual override",
            // so the metadata file / verified catalogue rules remain active.
            const int storedVideopacPlus = api.columnInt(select.Get(), 28);
            if (storedVideopacPlus >= 0)
            {
                game.videopacPlusState = storedVideopacPlus != 0 ? 1 : 0;
                game.videopacPlus = game.videopacPlusState ? "Yes" : "No";
            }
            const int storedG7000 = api.columnInt(select.Get(), 29);
            if (storedG7000 >= 0)
                game.compatibleG7000 = storedG7000 != 0 ? 1 : 0;
            const int storedG7400 = api.columnInt(select.Get(), 30);
            if (storedG7400 >= 0)
                game.compatibleG7400 = storedG7400 != 0 ? 1 : 0;
            const int storedPlusGraphics = api.columnInt(select.Get(), 31);
            if (storedPlusGraphics >= 0)
                game.enhancedPlusGraphics = storedPlusGraphics != 0 ? 1 : 0;
            const int storedRomEdition = api.columnInt(select.Get(), 32);
            if (storedRomEdition >= 0 && storedRomEdition <= 3)
                game.romEdition = storedRomEdition;
            // Per-game launch region: tolerate any stored value outside
            // 0..2 by treating it as Global, so a damaged column can never
            // force an unexpected video mode.
            const int storedRegionOverride = api.columnInt(select.Get(), 34);
            game.regionOverride =
                (storedRegionOverride >= 0 && storedRegionOverride <= 2)
                    ? storedRegionOverride : 0;

            game.favorite = api.columnInt(select.Get(), 9) != 0;
            game.playCount = api.columnInt(select.Get(), 10);
            game.lastPlayed = static_cast<std::time_t>(api.columnInt(select.Get(), 11));
            // Real SQLite primary key for the read-only Database ID display.
            game.databaseId = static_cast<long long>(api.columnInt(select.Get(), 33));
            ++result.matchedGames;
        }
        else
        {
            result.unmatchedRomFilenames.push_back(game.filename);
        }
        api.reset(select.Get());
        api.clearBindings(select.Get());
    }

    std::ostringstream message;
    message << "Database ready: " << result.matchedGames << " of "
            << library.Count() << " library games matched";
    if (result.importedGameList)
        message << ", " << result.importedRecords << " records refreshed";
    else
        message << ", no Gamelist.txt found";
    if (result.migrated)
        message << ", Beta 5 migration: " << result.catalogueRowsInserted
                << " rows inserted, " << result.catalogueRowsUpdated
                << " rows merged";
    message << ". DB: " << DatabasePath().string();
    result.message = message.str();
    return result;
}


bool GameDatabase::SetFavorite(const std::string& romFilename, bool favorite) const
{
    WinSQLite api;
    if (!api.Available())
        return false;

    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK)
        return false;

    Statement statement(api, handle.Get(),
        "UPDATE games SET favorite=? WHERE rom_filename=? COLLATE NOCASE;");
    if (!statement)
        return false;

    api.bindInt(statement.Get(), 1, favorite ? 1 : 0);
    BindText(api, statement.Get(), 2, romFilename);
    return api.step(statement.Get()) == SQLITE_DONE;
}

bool GameDatabase::RecordLaunch(const std::string& romFilename, std::time_t when) const
{
    WinSQLite api;
    if (!api.Available())
        return false;

    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK)
        return false;

    Statement statement(api, handle.Get(),
        "UPDATE games SET play_count=play_count+1,last_played=? "
        "WHERE rom_filename=? COLLATE NOCASE;");
    if (!statement)
        return false;

    api.bindInt(statement.Get(), 1, static_cast<int>(when));
    BindText(api, statement.Get(), 2, romFilename);
    return api.step(statement.Get()) == SQLITE_DONE;
}


bool GameDatabase::SaveUserMetadata(const GameInfo& game,
    const ConsoleMetadataWrite& consoleWrite) const
{
    WinSQLite api;
    if (!api.Available()) return false;
    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK) return false;
    Statement statement(api, handle.Get(),
        "UPDATE games SET user_title=?,year=?,publisher=?,developer=?,genre=?,"
        "players=?,controls=?,voice_module=?,rating=?,"
        "short_description=?,user_description=?,trivia=?,manual_path=?,user_catalog_id=?,"
        "user_rating=? "
        "WHERE rom_filename=? COLLATE NOCASE;");
    if (!statement) return false;
    std::string manualPath;
    if (!game.manual.empty())
    {
        std::error_code error;
        const std::filesystem::path relative = std::filesystem::relative(game.manual, basePath_, error);
        manualPath = error ? game.manual.string() : relative.string();
    }
    const std::string values[] = {
        game.title, game.year, game.publisher, game.developer, game.genre,
        game.players, game.controls, game.voiceModule,
        game.rating, game.shortDescription, game.description, game.trivia,
        manualPath, game.catalogId
    };
    for (int index = 0; index < 14; ++index)
        if (!BindText(api, statement.Get(), index + 1, values[index])) return false;
    // games.user_rating is an INTEGER column; clamp defensively before binding.
    const int safeUserRating = (game.userRating >= 0 && game.userRating <= 5)
        ? game.userRating : 0;
    api.bindInt(statement.Get(), 15, safeUserRating);
    if (!BindText(api, statement.Get(), 16, game.filename)) return false;
    if (api.step(statement.Get()) != SQLITE_DONE) return false;

    // Console metadata is written column-by-column. A field the user did not
    // touch keeps its stored value (including -1 = no override), so simply
    // opening and saving the editor cannot turn Unknown into Yes/No.
    Statement consoleStatement(api, handle.Get(),
        "UPDATE games SET "
        "user_videopac_plus=CASE WHEN ? THEN ? ELSE user_videopac_plus END,"
        "videopac_plus_text=CASE WHEN ? THEN ? ELSE videopac_plus_text END,"
        "user_g7000_compatible=CASE WHEN ? THEN ? ELSE user_g7000_compatible END,"
        "user_g7400_compatible=CASE WHEN ? THEN ? ELSE user_g7400_compatible END,"
        "user_plus_graphics=CASE WHEN ? THEN ? ELSE user_plus_graphics END,"
        "user_rom_edition=CASE WHEN ? THEN ? ELSE user_rom_edition END,"
        "user_region_override=CASE WHEN ? THEN ? ELSE user_region_override END "
        "WHERE rom_filename=? COLLATE NOCASE;");
    if (!consoleStatement) return false;
    api.bindInt(consoleStatement.Get(), 1, consoleWrite.writeVideopacPlus ? 1 : 0);
    api.bindInt(consoleStatement.Get(), 2, consoleWrite.videopacPlus);
    api.bindInt(consoleStatement.Get(), 3, consoleWrite.writeVideopacPlus ? 1 : 0);
    const std::string videopacPlusText = consoleWrite.videopacPlus == 1 ? "Yes"
        : (consoleWrite.videopacPlus == 0 ? "No" : "");
    if (!BindText(api, consoleStatement.Get(), 4, videopacPlusText)) return false;
    api.bindInt(consoleStatement.Get(), 5, consoleWrite.writeG7000 ? 1 : 0);
    api.bindInt(consoleStatement.Get(), 6, consoleWrite.g7000);
    api.bindInt(consoleStatement.Get(), 7, consoleWrite.writeG7400 ? 1 : 0);
    api.bindInt(consoleStatement.Get(), 8, consoleWrite.g7400);
    api.bindInt(consoleStatement.Get(), 9, consoleWrite.writePlusGraphics ? 1 : 0);
    api.bindInt(consoleStatement.Get(), 10, consoleWrite.plusGraphics);
    api.bindInt(consoleStatement.Get(), 11, consoleWrite.writeRomEdition ? 1 : 0);
    api.bindInt(consoleStatement.Get(), 12,
        (consoleWrite.romEdition >= 0 && consoleWrite.romEdition <= 3)
            ? consoleWrite.romEdition : -1);
    api.bindInt(consoleStatement.Get(), 13,
        consoleWrite.writeRegionOverride ? 1 : 0);
    api.bindInt(consoleStatement.Get(), 14,
        (consoleWrite.regionOverride >= 0 && consoleWrite.regionOverride <= 2)
            ? consoleWrite.regionOverride : 0);
    if (!BindText(api, consoleStatement.Get(), 15, game.filename)) return false;
    return api.step(consoleStatement.Get()) == SQLITE_DONE;
}

std::size_t GameDatabase::ExportConsoleMetadataOverrides(
    const std::filesystem::path& outputPath) const
{
    WinSQLite api;
    if (!api.Available()) return 0;
    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) return 0;

    Statement select(api, handle.Get(),
        "SELECT rom_filename,"
        "CASE WHEN user_title<>'' THEN user_title ELSE title END,"
        "user_catalog_id,user_videopac_plus,"
        "user_g7000_compatible,user_g7400_compatible,user_plus_graphics "
        "FROM games "
        "WHERE user_videopac_plus>=0 OR "
        "user_g7000_compatible>=0 OR user_g7400_compatible>=0 OR "
        "user_plus_graphics>=0 "
        "ORDER BY rom_filename COLLATE NOCASE;");
    if (!select) return 0;

    std::error_code error;
    if (!outputPath.parent_path().empty())
        std::filesystem::create_directories(outputPath.parent_path(), error);
    std::ofstream output(outputPath, std::ios::binary | std::ios::trunc);
    if (!output) return 0;

    const auto csvField = [](const std::string& value) -> std::string
    {
        if (value.find_first_of(",\"\r\n") == std::string::npos)
            return value;
        std::string escaped = "\"";
        for (char c : value)
        {
            if (c == '"') escaped += '"';
            escaped += c;
        }
        escaped += '"';
        return escaped;
    };
    const auto triState = [](int value) -> std::string
    {
        if (value == 1) return "yes";
        if (value == 0) return "no";
        return "unknown";
    };

    output << "rom_filename,title,catalog_id,videopac_plus,"
              "g7000_compatible,g7400_compatible,enhanced_plus_graphics\n";

    std::size_t exported = 0;
    while (api.step(select.Get()) == SQLITE_ROW)
    {
        const std::string filename = ColumnString(api, select.Get(), 0);
        const std::string title = ColumnString(api, select.Get(), 1);
        const std::string catalogId = ColumnString(api, select.Get(), 2);
        int videopacPlus = api.columnInt(select.Get(), 3);
        const int g7000 = api.columnInt(select.Get(), 4);
        const int g7400 = api.columnInt(select.Get(), 5);
        const int plusGraphics = api.columnInt(select.Get(), 6);

        output << csvField(filename) << ','
               << csvField(title) << ','
               << csvField(catalogId) << ','
               << triState(videopacPlus) << ','
               << triState(g7000) << ','
               << triState(g7400) << ','
               << triState(plusGraphics) << '\n';
        ++exported;
    }
    output.flush();
    return output ? exported : 0;
}


bool GameDatabase::RenameRomFilename(const std::string& oldFilename,
    const std::string& newFilename) const
{
    if (oldFilename.empty() || newFilename.empty())
        return false;
    if (_stricmp(oldFilename.c_str(), newFilename.c_str()) == 0)
        return true;

    WinSQLite api;
    if (!api.Available()) return false;
    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK) return false;

    Statement statement(api, handle.Get(),
        "UPDATE games SET rom_filename=? WHERE rom_filename=? COLLATE NOCASE;");
    if (!statement) return false;
    if (!BindText(api, statement.Get(), 1, newFilename)) return false;
    if (!BindText(api, statement.Get(), 2, oldFilename)) return false;
    return api.step(statement.Get()) == SQLITE_DONE;
}


bool GameDatabase::DeleteGameRecord(const std::string& romFilename) const
{
    if (romFilename.empty()) return false;

    WinSQLite api;
    if (!api.Available()) return false;
    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK) return false;

    Statement statement(api, handle.Get(),
        "DELETE FROM games WHERE rom_filename=? COLLATE NOCASE;");
    if (!statement) return false;
    if (!BindText(api, statement.Get(), 1, romFilename)) return false;
    return api.step(statement.Get()) == SQLITE_DONE;
}


// --- Manual DELETE GAME DATA support -------------------------------
//
// A persistent delete needs a suppression marker, otherwise the next
// catalogue seed (InitializeAndPopulate) would simply re-insert the entry.
// The marker table is created lazily and is database-only: it never
// touches ROM files, media or any other entry.

bool GameDatabase::SuppressCatalogEntry(const std::string& romFilename) const
{
    if (romFilename.empty()) return false;

    WinSQLite api;
    if (!api.Available()) return false;
    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK) return false;

    std::string error;
    const char* schema =
        "CREATE TABLE IF NOT EXISTS suppressed_catalog_entries ("
        "rom_filename TEXT PRIMARY KEY COLLATE NOCASE"
        ");";
    if (!Execute(api, handle.Get(), schema, error)) return false;

    Statement statement(api, handle.Get(),
        "INSERT OR IGNORE INTO suppressed_catalog_entries(rom_filename) VALUES(?);");
    if (!statement) return false;
    if (!BindText(api, statement.Get(), 1, romFilename)) return false;
    return api.step(statement.Get()) == SQLITE_DONE;
}

bool GameDatabase::IsCatalogEntrySuppressed(const std::string& romFilename) const
{
    if (romFilename.empty()) return false;

    WinSQLite api;
    if (!api.Available()) return false;
    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK) return false;

    std::string error;
    const char* schema =
        "CREATE TABLE IF NOT EXISTS suppressed_catalog_entries ("
        "rom_filename TEXT PRIMARY KEY COLLATE NOCASE"
        ");";
    if (!Execute(api, handle.Get(), schema, error)) return false;

    Statement statement(api, handle.Get(),
        "SELECT 1 FROM suppressed_catalog_entries WHERE rom_filename=? COLLATE NOCASE LIMIT 1;");
    if (!statement) return false;
    if (!BindText(api, statement.Get(), 1, romFilename)) return false;
    return api.step(statement.Get()) == SQLITE_ROW;
}

std::vector<std::string> GameDatabase::LoadSuppressedCatalogEntries() const
{
    std::vector<std::string> result;

    WinSQLite api;
    if (!api.Available()) return result;
    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK) return result;

    std::string error;
    const char* schema =
        "CREATE TABLE IF NOT EXISTS suppressed_catalog_entries ("
        "rom_filename TEXT PRIMARY KEY COLLATE NOCASE"
        ");";
    if (!Execute(api, handle.Get(), schema, error)) return result;

    Statement statement(api, handle.Get(),
        "SELECT rom_filename FROM suppressed_catalog_entries;");
    if (!statement) return result;
    while (api.step(statement.Get()) == SQLITE_ROW)
    {
        if (const unsigned char* text = api.columnText(statement.Get(), 0))
            result.emplace_back(reinterpret_cast<const char*>(text));
    }
    return result;
}


bool GameDatabase::ClearUserMetadata(const std::string& romFilename) const
{
    WinSQLite api;
    if (!api.Available()) return false;
    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK) return false;
    Statement statement(api, handle.Get(),
        "UPDATE games SET user_title='',year='',publisher='',developer='',genre='',"
        "players='',controls='',voice_module='',videopac_plus_text='',rating='',"
        "short_description='',user_description='',trivia='',manual_path='',user_catalog_id='',"
        "user_rating=0,user_rom_edition=-1,user_region_override=0 "
        "WHERE rom_filename=? COLLATE NOCASE;");
    if (!statement) return false;
    BindText(api, statement.Get(), 1, romFilename);
    return api.step(statement.Get()) == SQLITE_DONE;
}


bool GameDatabase::InitializeProjectPages() const
{
    WinSQLite api;
    if (!api.Available()) return false;
    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK) return false;

    std::string error;
    const char* schema =
        "CREATE TABLE IF NOT EXISTS project_pages ("
        "page_key TEXT PRIMARY KEY COLLATE NOCASE,"
        "title TEXT NOT NULL DEFAULT '',"
        "content TEXT NOT NULL DEFAULT '',"
        "sort_order INTEGER NOT NULL DEFAULT 0,"
        "updated_at TEXT NOT NULL DEFAULT (datetime('now'))"
        ");";
    if (!Execute(api, handle.Get(), schema, error)) return false;

    struct DefaultPage { const char* key; const char* title; const char* content; int order; };
    const DefaultPage defaults[] = {
        {"about", "About", "O2EM-NG\n\nBeta 5 \xE2\x80\x94 v5.0.2\n\nPowered by the new NG core", 0},
        {"credits", "Credits", "ORIGINAL O2EM - Free Odyssey2 / Videopac+ Emulator\n\nCreated by Daniel Boris <dboris@comcast.net> - (c) 1997, 1998\nDeveloped by Andre de la Rocha <adlroc@users.sourceforge.net>\nArlindo M. de Oliveira <dgtec@users.sourceforge.net>\n\nOriginal O2EM project website:\nhttp://o2em.sourceforge.net\n\nO2EM-NG\n\nProject direction and Windows modernization:\nBengt-Ove Peltz\n\nTHIRD-PARTY TECHNOLOGY\n\nSDL3\nSQLite\nPDFium\nMicrosoft Visual Studio and Windows SDK", 1},
        {"special_thanks", "Special Thanks", "Videopac and Odyssey2 communities\n\nCollectors and archivists\n\nMark Guttenbrunner (Manopac)\nFor his extensive work on the original O2EM emulator and his invaluable contributions to understanding and preserving the Philips Videopac/Odyssey2 hardware. His research and emulation work remains an important technical reference for O2EM-NG.\n\nBrian Dehli - Tvspil.dk\nFor his kind assistance in locating rare Videopac documentation, and for his dedication to preserving Philips Videopac hardware, games and history through his extensive private collection at Tvspil.dk. His knowledge and willingness to help are greatly appreciated by the O2EM-NG project.", 2},
        {"roadmap", "Roadmap", "BETA 5 - v5.1.0\nNG emulation core\nG7000 / G7400 convergence\nThe Voice\nC7010 special hardware\nG7400 / Videopac+ improvements\nPer-game Region Override\nMetadata, ROM edition and library\nCompatibility and regression testing", 3},
        {"release_notes", "Release Notes", "5.0.2 - Beta 5 Licensing & Attribution Update\n\nLicensing, copyright, attribution and source-provenance update: restored O2EM notices and Clarified Artistic modification notices, added MAME BSD-3-Clause and third-party notices, added source provenance and canonical credits, and expanded About, Credits and Special Thanks. The NG emulation engines, C7010 support and user data are unchanged.\n\nOlder release history remains available in Docs/CHANGELOG.md.", 4}
    };
    Statement insert(api, handle.Get(),
        "INSERT OR IGNORE INTO project_pages(page_key,title,content,sort_order) VALUES(?,?,?,?);");
    if (!insert) return false;
    for (const DefaultPage& page : defaults)
    {
        BindText(api, insert.Get(), 1, page.key);
        BindText(api, insert.Get(), 2, page.title);
        BindText(api, insert.Get(), 3, page.content);
        api.bindInt(insert.Get(), 4, page.order);
        if (api.step(insert.Get()) != SQLITE_DONE) return false;
        api.reset(insert.Get());
        api.clearBindings(insert.Get());
    }

    // Refresh only untouched old defaults. A user-edited page is left alone.
    struct MigratedPage { const char* key; const char* oldContent; const char* newContent; };
    const MigratedPage migrated[] = {
        {"about",
         "O2EM-NG is a modern Windows continuation of the original O2EM emulator.\n\nMission\nPreserve the original emulation core while modernizing the surrounding Windows experience.\n\nProject principles\nCompatibility before features. Accuracy before speed. Preservation before convenience.\n\nPlatform\nWindows x64, C/C++, SDL3, SQLite and PDFium.",
         "O2EM-NG\n\nBeta 5 \xE2\x80\x94 v5.0.2\n\nPowered by the new NG core"},
        {"roadmap",
         "BETA 3\nAbout and project information system\nCredits and Special Thanks\nShelf View status review\nFrontend polish\nRegression testing\nDocumentation and release package\n\nFUTURE\nAdd planned features and priorities here.",
         "BETA 5 - v5.1.0\nNG emulation core\nG7000 / G7400 convergence\nThe Voice\nC7010 special hardware\nG7400 / Videopac+ improvements\nPer-game Region Override\nMetadata, ROM edition and library\nCompatibility and regression testing"},
        {"release_notes",
         "0.24.0-beta - Beta 3\n\nAdd the final Beta 3 release notes here before packaging.\n\nOlder release history remains available in Docs/CHANGELOG.md.",
         "5.0.2 - Beta 5 Licensing & Attribution Update\n\nLicensing, copyright, attribution and source-provenance update: restored O2EM notices and Clarified Artistic modification notices, added MAME BSD-3-Clause and third-party notices, added source provenance and canonical credits, and expanded About, Credits and Special Thanks. The NG emulation engines, C7010 support and user data are unchanged.\n\nOlder release history remains available in Docs/CHANGELOG.md."}
    };
    Statement update(api, handle.Get(),
        "UPDATE project_pages SET content=?, updated_at=datetime('now') "
        "WHERE page_key=? COLLATE NOCASE AND content=?;");
    if (!update) return false;
    for (const MigratedPage& page : migrated)
    {
        BindText(api, update.Get(), 1, page.newContent);
        BindText(api, update.Get(), 2, page.key);
        BindText(api, update.Get(), 3, page.oldContent);
        if (api.step(update.Get()) != SQLITE_DONE) return false;
        api.reset(update.Get());
        api.clearBindings(update.Get());
    }
    return true;
}

std::vector<ProjectPage> GameDatabase::LoadProjectPages() const
{
    std::vector<ProjectPage> pages;
    WinSQLite api;
    if (!api.Available()) return pages;
    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK) return pages;
    Statement statement(api, handle.Get(),
        "SELECT page_key,title,content,sort_order FROM project_pages ORDER BY sort_order,page_key;");
    if (!statement) return pages;
    while (api.step(statement.Get()) == SQLITE_ROW)
    {
        ProjectPage page;
        const unsigned char* key = api.columnText(statement.Get(), 0);
        const unsigned char* title = api.columnText(statement.Get(), 1);
        const unsigned char* content = api.columnText(statement.Get(), 2);
        page.pageKey = key ? reinterpret_cast<const char*>(key) : "";
        page.title = title ? reinterpret_cast<const char*>(title) : "";
        page.content = content ? reinterpret_cast<const char*>(content) : "";
        page.sortOrder = api.columnInt(statement.Get(), 3);
        if (page.pageKey == "contributors")
            continue;
        pages.push_back(std::move(page));
    }
    return pages;
}

bool GameDatabase::SaveProjectPage(const ProjectPage& page) const
{
    WinSQLite api;
    if (!api.Available()) return false;
    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK) return false;
    Statement statement(api, handle.Get(),
        "UPDATE project_pages SET title=?,content=?,sort_order=?,updated_at=datetime('now') "
        "WHERE page_key=? COLLATE NOCASE;");
    if (!statement) return false;
    BindText(api, statement.Get(), 1, page.title);
    BindText(api, statement.Get(), 2, page.content);
    api.bindInt(statement.Get(), 3, page.sortOrder);
    BindText(api, statement.Get(), 4, page.pageKey);
    return api.step(statement.Get()) == SQLITE_DONE;
}

std::vector<GameIdentity> GameDatabase::LoadGameIdentityMap() const
{
    std::vector<GameIdentity> identities;

    WinSQLite api;
    if (!api.Available())
        return identities;

    const std::string databasePathString = DatabasePath().string();
    DatabaseHandle handle(api);
    // Read-only access: the main database is never created or modified here in
    // a way that matters, but opening with OPEN_READWRITE|CREATE matches the
    // rest of the class and is safe when the file already exists.
    if (api.openV2(databasePathString.c_str(), handle.Address(),
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) != SQLITE_OK)
        return identities;

    Statement statement(api, handle.Get(),
        "SELECT id,rom_filename FROM games;");
    if (!statement)
        return identities;

    while (api.step(statement.Get()) == SQLITE_ROW)
    {
        GameIdentity identity;
        identity.id = static_cast<long long>(api.columnInt(statement.Get(), 0));
        identity.romFilename = ColumnString(api, statement.Get(), 1);
        identities.push_back(std::move(identity));
    }
    return identities;
}
