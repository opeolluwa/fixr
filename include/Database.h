//
// Created by URANIUM on 07/12/2026.
//

#ifndef SCRABBLE_DATABASE_H
#define SCRABBLE_DATABASE_H

#include <optional>
#include <sqlite3.h>
#include <string>
#include <string_view>

namespace scrabble::database {
struct Player {
    std::string name;
};

class Database {
    sqlite3* DB{};

public:
    void run_migrations() const;

    void open_database();

    ~Database();

    Database(const Database&) = delete;

    Database& operator=(const Database&) = delete;

    std::optional<Player> find_player(std::string_view identifier) const;

    Player create_player(std::string_view identifier, std::string_view name);

    explicit Database(const std::string_view& path);
};
} // namespace scrabble::database

#endif // SCRABBLE_DATABASE_H
