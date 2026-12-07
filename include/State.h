//
// Created by URANIUM on 06/12/2026.
//

#ifndef SCRABBLE_STATE_H
#define SCRABBLE_STATE_H
#include "Dictionary.h"

#include <string>

#include "Database.h"
using scrabble::database::Database;

namespace scrabble::state {
    class State {
        Dictionary dictionary;
        std::string player;
        Database database;

    public:
        State(Dictionary dictionary, std::string_view player, const Database &database);
    };
} // namespace scrabble::state

#endif // SCRABBLE_STATE_H
