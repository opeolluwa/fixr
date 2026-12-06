//
// Created by URANIUM on 06/12/2026.
//

#include "../include/State.h"

#include "Dictionary.h"

#include <string>
#include <string_view>

using fixr::Dictionary;
using fixr::state::State;

namespace fixr::state {
State::State(const Dictionary& dictionary, const std::string_view player)
    : dictionary(dictionary), player(player) {};
}
