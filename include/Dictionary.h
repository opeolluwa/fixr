//
// Created by URANIUM on 06/12/2026.
//

#ifndef SCRABBLE_DICTIONARY_H
#define SCRABBLE_DICTIONARY_H

#include "Word.h"
#include "Error.h"

#include <expected>
#include <optional>
#include <random>
#include <vector>

namespace scrabble {
class Dictionary {
    std::vector<Word> dictionary;
    mutable std::mt19937 engine{std::random_device{}()};

public:
    std::optional<Word> fetch_random_word() const;

    std::expected<void, scrabble::error::WordExtractError> load_words();
};
} // namespace scrabble

#endif // SCRABBLE_DICTIONARY_H
