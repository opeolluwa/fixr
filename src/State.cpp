//
// Created by URANIUM on 06/12/2026.
//

#include "../include/State.h"

#include "Dictionary.h"

#include <string>
#include <string_view>
#include <utility>

#include "Database.h"

using scrabble::Dictionary;
using scrabble::state::State;
using scrabble::database::Database;

namespace scrabble::state {
    State::State(Dictionary dictionary, const std::string_view player, const Database &database)
        : dictionary(std::move(dictionary)), player(player), database(database) {
    };
}
