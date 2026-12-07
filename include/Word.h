//
// Created by URANIUM on 06/12/2026.
//

#ifndef SCRABBLE_WORD_H
#define SCRABBLE_WORD_H
#include <random>
#include <string>
#include <string_view>

namespace scrabble {
struct ScrambledWord {
    std::string word;
    std::string definition;
    std::string scrambled;
};

class Word {
    std::string word;
    std::string definition;
    mutable std::mt19937 engine{std::random_device{}()};

    std::string scramble_word() const;

public:
    const std::string& get_definition() const;

    ScrambledWord load_scrambled() const;

    Word(std::string_view word, std::string_view definition);

    static Word empty();
};
} // namespace scrabble

#endif // SCRABBLE_WORD_H
