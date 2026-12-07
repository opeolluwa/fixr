//
// Created by URANIUM on 06/12/2026.
//

#ifndef SCRABBLE_STATE_H
#define SCRABBLE_STATE_H
#include "Dictionary.h"

#include <string>

namespace scrabble::state {
class State {
    Dictionary dictionary;
    std::string player;

public:
    State(const Dictionary& dictionary, const std::string_view player);
};
} // namespace scrabble::state

#endif // SCRABBLE_STATE_H
