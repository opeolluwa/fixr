//
// Created by URANIUM on 06/12/2026.
//

#include "../include/Word.h"

#include <algorithm>


namespace scrabble {
Word::Word(const std::string_view word, const std::string_view definition)
    : word(word), definition(definition) {}

const std::string& Word::get_definition() const {
    return definition;
}

std::string Word::scramble_word() const {
    std::string scrambled = word;
    if (scrambled.size() < 2)
        return scrambled;

    for (int attempt = 0; attempt < 10; ++attempt) {
        std::shuffle(scrambled.begin(), scrambled.end(), engine);
        if (scrambled != word)
            break;
    }
    return scrambled;
}

ScrambledWord Word::load_scrambled() const {
    return ScrambledWord{word, definition, scramble_word()};
}

Word Word::empty() {
    return Word({}, {});
}
} // namespace scrabble
