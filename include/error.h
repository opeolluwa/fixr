//
// Created by URANIUM on 06/12/2026.
//

#ifndef FIXR_ERROR_H
#define FIXR_ERROR_H

#include <string>
#include <string_view>

namespace fixr::error {
class ApplicationError {
    std::string source;
    std::string message;

public:
    ApplicationError(std::string_view src, std::string_view msg);
};

class WordExtractError : public ApplicationError {
public:
    WordExtractError(std::string_view src, std::string_view msg);
};
} // namespace fixr::error
#endif // FIXR_ERROR_H
