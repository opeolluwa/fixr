//
// Created by URANIUM on 06/12/2026.
//

#include "../include/State.h"

#include "Dictionary.h"

#include <string>
#include <string_view>

using scrabble::Dictionary;
using scrabble::state::State;

namespace scrabble::state {
State::State(const Dictionary& dictionary, const std::string_view player)
    : dictionary(dictionary), player(player) {};
}
