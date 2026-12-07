//
// Created by URANIUM on 07/12/2026.
//

#ifndef SCRABBLE_MIGRATION_H
#define SCRABBLE_MIGRATION_H

#include <string_view>

namespace scrabble::database {
    struct Migration {
        int version;
        std::string_view name;
        std::string_view sql;
    };

    extern const Migration v001CreateTables;
} // database

#endif //SCRABBLE_MIGRATION_H
