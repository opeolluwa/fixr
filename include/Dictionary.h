//
// Created by URANIUM on 06/12/2026.
//

#ifndef FIXR_DICTIONARY_H
#define FIXR_DICTIONARY_H

#include "Word.h"
#include "error.h"

#include <expected>
#include <optional>
#include <random>
#include <vector>

namespace fixr {
class Dictionary {
    std::vector<Word> dictionary;
    mutable std::mt19937 engine{std::random_device{}()};

public:
    std::optional<Word> fetch_random_word() const;

    std::expected<void, fixr::error::WordExtractError> load_words();
};
} // namespace fixr

#endif // FIXR_DICTIONARY_H
