//
// Created by URANIUM on 06/12/2026.
//

#ifndef FIXR_STATE_H
#define FIXR_STATE_H
#include "Dictionary.h"

#include <string>

namespace fixr::state {
class State {
    Dictionary dictionary;
    std::string player;

public:
    State(const Dictionary& dictionary, const std::string_view player);
};
} // namespace fixr::state

#endif // FIXR_STATE_H
