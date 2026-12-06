//
// Created by URANIUM on 06/12/2026.
//

#include "../include/error.h"

#include <string_view>

namespace fixr::error {
ApplicationError::ApplicationError(const std::string_view src, const std::string_view msg)
    : source(src), message(msg) {}

WordExtractError::WordExtractError(const std::string_view src, const std::string_view msg)
    : ApplicationError(src, msg) {}
} // namespace fixr::error
