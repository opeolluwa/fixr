//
// Created by URANIUM on 07/12/2026.
//

#include "../include/Database.h"

#include "../include/Error.h"
#include "migrations/Migration.h"

#include <array>
#include <exception>
#include <sqlite3.h>

namespace scrabble::database {
const std::array<Migration, 1> migrations{v001CreateTables};

void Database::run_migrations() const {
    char* error_message = nullptr;

    const char* tracking_sql = R"(
        CREATE TABLE IF NOT EXISTS schema_migrations (
            version INTEGER PRIMARY KEY,
            name TEXT NOT NULL,
            applied_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
        );
    )";

    int result = sqlite3_exec(DB, tracking_sql, nullptr, nullptr, &error_message);

    if (result != SQLITE_OK) {
        std::string message = error_message ? error_message : sqlite3_errmsg(DB);

        sqlite3_free(error_message);
        throw error::DatabaseError(message);
    }

    for (const auto& migration : migrations) {
        sqlite3_stmt* statement = nullptr;

        result = sqlite3_prepare_v2(DB, "SELECT 1 FROM schema_migrations WHERE version = ?;", -1,
                                    &statement, nullptr);

        if (result != SQLITE_OK) {
            throw error::DatabaseError(sqlite3_errmsg(DB));
        }

        sqlite3_bind_int(statement, 1, migration.version);

        const int status = sqlite3_step(statement);
        sqlite3_finalize(statement);

        if (status == SQLITE_ROW) {
            continue;
        }

        if (status != SQLITE_DONE) {
            throw error::DatabaseError(sqlite3_errmsg(DB));
        }

        // Apply migration atomically.
        result = sqlite3_exec(DB, "BEGIN IMMEDIATE;", nullptr, nullptr, nullptr);

        if (result != SQLITE_OK) {
            throw error::DatabaseError(sqlite3_errmsg(DB));
        }

        try {
            result = sqlite3_exec(DB, migration.sql.data(), nullptr, nullptr, &error_message);

            if (result != SQLITE_OK) {
                std::string message = error_message ? error_message : sqlite3_errmsg(DB);

                sqlite3_free(error_message);
                error_message = nullptr;

                throw error::DatabaseError(message);
            }

            result = sqlite3_prepare_v2(
                DB, "INSERT INTO schema_migrations (version, name) VALUES (?, ?);", -1, &statement,
                nullptr);

            if (result != SQLITE_OK) {
                throw error::DatabaseError(sqlite3_errmsg(DB));
            }

            sqlite3_bind_int(statement, 1, migration.version);

            sqlite3_bind_text(statement, 2, migration.name.data(),
                              static_cast<int>(migration.name.size()), SQLITE_TRANSIENT);

            result = sqlite3_step(statement);
            sqlite3_finalize(statement);
            statement = nullptr;

            if (result != SQLITE_DONE) {
                throw error::DatabaseError(sqlite3_errmsg(DB));
            }

            result = sqlite3_exec(DB, "COMMIT;", nullptr, nullptr, nullptr);

            if (result != SQLITE_OK) {
                throw error::DatabaseError(sqlite3_errmsg(DB));
            }
        } catch (...) {
            if (statement) {
                sqlite3_finalize(statement);
            }

            sqlite3_exec(DB, "ROLLBACK;", nullptr, nullptr, nullptr);
            throw;
        }
    }
}

Database::Database(const std::string_view& path) {
    const std::string database_path(path);

    const int result = sqlite3_open(database_path.c_str(), &DB);

    if (result != SQLITE_OK) {
        const std::string message = DB ? sqlite3_errmsg(DB) : "Unable to open database";

        if (DB) {
            sqlite3_close(DB);
            DB = nullptr;
        }

        throw error::DatabaseError(message);
    }

    sqlite3_exec(DB, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);

    run_migrations();
}

std::optional<Player> Database::find_player(const std::string_view identifier) const {
    sqlite3_stmt* statement = nullptr;

    const int result = sqlite3_prepare_v2(DB, "SELECT name FROM players WHERE id = ? LIMIT 1;", -1,
                                          &statement, nullptr);

    if (result != SQLITE_OK) {
        throw error::DatabaseError(sqlite3_errmsg(DB));
    }

    sqlite3_bind_text(statement, 1, identifier.data(), static_cast<int>(identifier.size()),
                      SQLITE_TRANSIENT);

    std::optional<Player> player{};

    const int status = sqlite3_step(statement);

    if (status == SQLITE_ROW) {
        const auto* name = reinterpret_cast<const char*>(sqlite3_column_text(statement, 0));

        if (name) {
            player = Player{.name = name};
        }
    }

    std::string error_message{};

    if (status != SQLITE_ROW && status != SQLITE_DONE) {
        error_message = sqlite3_errmsg(DB);
    }

    sqlite3_finalize(statement);

    if (!error_message.empty()) {
        throw error::DatabaseError(error_message);
    }

    return player;
}

Player Database::create_player(const std::string_view identifier, const std::string_view name) {
    sqlite3_stmt* statement = nullptr;

    const int result = sqlite3_prepare_v2(
        DB,
        "INSERT INTO players (id, name) VALUES (?, ?) "
        "ON CONFLICT(id) DO UPDATE SET name = excluded.name, updated_at = CURRENT_TIMESTAMP;",
        -1, &statement, nullptr);

    if (result != SQLITE_OK) {
        throw error::DatabaseError(sqlite3_errmsg(DB));
    }

    sqlite3_bind_text(statement, 1, identifier.data(), static_cast<int>(identifier.size()),
                      SQLITE_TRANSIENT);
    sqlite3_bind_text(statement, 2, name.data(), static_cast<int>(name.size()), SQLITE_TRANSIENT);

    const int status = sqlite3_step(statement);

    std::string error_message{};

    if (status != SQLITE_DONE) {
        error_message = sqlite3_errmsg(DB);
    }

    sqlite3_finalize(statement);

    if (!error_message.empty()) {
        throw error::DatabaseError(error_message);
    }

    return Player{.name = std::string(name)};
}
} // namespace scrabble::database
