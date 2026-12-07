#include "Migration.h"

namespace scrabble::database {

    const Migration v001CreateTables{
        .version = 1,
        .name = "create_tables",
        .sql = R"(
        CREATE TABLE players (
            id TEXT PRIMARY KEY NOT NULL,
            name TEXT NOT NULL,
            created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
            updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
        );

        CREATE TABLE game_plays (
            id TEXT PRIMARY KEY NOT NULL,
            player_id TEXT NOT NULL,
            status TEXT NOT NULL DEFAULT 'INPROGRESS'
                CHECK (status IN ('INPROGRESS', 'CONCLUDED')),
            score INTEGER NOT NULL DEFAULT 0,
            created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
            updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (player_id)
                REFERENCES players(id)
                ON DELETE CASCADE
        );

        CREATE INDEX idx_game_plays_player_id
            ON game_plays(player_id);
    )"
    };

}