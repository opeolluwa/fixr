//
// Created by URANIUM on 06/12/2026.
//

#include "../include/Word.h"

namespace fixr {
Word::Word(const std::string_view word, const std::string_view definition)
    : word(word), definition(definition) {}

std::string Word::get_definition() const {
    return definition;
}

static Word empty() {
    return Word("", "");
}
} // namespace fixr
