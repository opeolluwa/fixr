//
// Created by URANIUM on 06/12/2026.
//

#ifndef FIXR_WORD_H
#define FIXR_WORD_H
#include <string>
#include <string_view>

namespace fixr {
class Word {
    std::string word;
    std::string definition;

    std::string_view scramble_word() const;

public:
    std::string get_definition() const;

    std::string_view load_scrambled() const;

    Word(std::string_view word, std::string_view definition);

    static Word empty();
};
} // namespace fixr

#endif // FIXR_WORD_H
