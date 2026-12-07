//
// Created by URANIUM on 06/12/2026.
//

#include "../include/Error.h"

#include <format>
#include <iostream>
#include <string_view>

namespace scrabble::error {
ApplicationError::ApplicationError(const std::string_view src, const std::string_view msg)
    : runtime_error(msg.data()), source(src), message(msg) {
}

void ApplicationError::display() {
    auto error_message = std::format("{} occurred due to {}", this->source, this->message);
    std::cout << error_message << std::endl;
}
WordExtractError::WordExtractError(const std::string_view src, const std::string_view msg)
    : ApplicationError(src, msg) {}

DatabaseError::DatabaseError(const std::string_view msg) : ApplicationError("Database", msg) {}
} // namespace scrabble::error
