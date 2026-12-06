//
// Created by URANIUM on 06/12/2026.
//

#include "../include/Dictionary.h"

#include "../include/Word.h"
#include "../include/fixr.h"

#include <exception>
#include <expected>
#include <fstream>
#include <nlohmann/json.hpp>

using fixr::error::WordExtractError;
using nlohmann::json;

namespace fixr {
std::expected<void, WordExtractError> Dictionary::load_words() {
    std::ifstream data_source(DATA_SOURCE);
    if (!data_source)
        return std::unexpected(WordExtractError("Dictionary ", "cannot open " DATA_SOURCE));

    try {
        auto data = json::parse(data_source);
        std::vector<Word> words;
        words.reserve(data.size());
        for (const auto& item : data) {
            auto title = item.at("word").get<std::string>();
            auto definition = item.at("definition").get<std::string>();
            words.emplace_back(title, definition);
        }
        this->dictionary = std::move(words);
    } catch (std::exception& e) {
        return std::unexpected(WordExtractError("Dictionary", e.what()));
    }
    return {};
}

std::optional<Word> Dictionary::fetch_random_word() const {
    if (this->dictionary.empty())
        return std::nullopt;

    std::uniform_int_distribution<std::size_t> dist(0, this->dictionary.size() - 1);
    return this->dictionary[dist(this->engine)];
}
} // namespace fixr
