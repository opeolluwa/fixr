//
// Created by URANIUM on 06/12/2026.
//

#ifndef SCRABBLE_ERROR_H
#define SCRABBLE_ERROR_H

#include <stdexcept>
#include <string>
#include <string_view>

namespace scrabble::error {
class ApplicationError : public std::runtime_error {
    std::string source;
    std::string message;

public:
    ApplicationError(std::string_view src, std::string_view msg);

    void display();

    explicit ApplicationError(const std::string_view msg) : std::runtime_error(std::string(msg)) {}
};

class WordExtractError : public ApplicationError {
public:
    WordExtractError(std::string_view src, std::string_view msg);
};

class DatabaseError : public ApplicationError {
public:
    DatabaseError(std::string_view msg);
};
} // namespace scrabble::error
#endif // SCRABBLE_ERROR_H
