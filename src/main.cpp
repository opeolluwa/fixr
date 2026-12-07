#include "raylib.h"

// clang-format off
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "cyber_style.h"
// clang-format on

#include "Dictionary.h"
#include "Scrabble.h"
#include "State.h"

#include <exception>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>

using scrabble::Dictionary;
using scrabble::ScrambledWord;
using scrabble::database::Database;
using scrabble::database::Player;
using scrabble::state::State;

namespace {
constexpr int WINDOW_WIDTH = 1000;
constexpr int WINDOW_HEIGHT = 700;
constexpr int FIELD_WIDTH = 240;
constexpr int FIELD_HEIGHT = 40;
constexpr float FIELD_X = (WINDOW_WIDTH - FIELD_WIDTH) / 2.0f;

std::string trim(const std::string_view value) {
    const auto first = value.find_first_not_of(" \t\r\n");

    if (first == std::string_view::npos) {
        return {};
    }

    const auto last = value.find_last_not_of(" \t\r\n");

    return std::string(value.substr(first, last - first + 1));
}

void draw_centered_label(const char* text, const float y, const float height = 20.0f) {
    const auto width = static_cast<float>(GuiGetTextWidth(text) + 8);

    GuiLabel({(WINDOW_WIDTH - width) / 2.0f, y, width, height}, text);
}
} // namespace

int main() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(60);
    GuiLoadStyleCyber();

    Dictionary dictionary{};
    Database database{"application.db"};

    char name_input[PLAYER_NAME_LENGTH + 1] = {0};
    std::string player_name{};
    std::string name_error{};
    std::optional<ScrambledWord> current_word{};
    std::optional<State> application_state{};
    bool name_submitted = false;
    bool name_edit_mode = true;

    try {
        dictionary.load_words();
    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));

        if (!name_submitted) {
            draw_centered_label("ENTER YOUR USERNAME", 220);
            draw_centered_label("Fix the scrambled word to earn points", 250);

            GuiTextBox({FIELD_X, 300, FIELD_WIDTH, FIELD_HEIGHT}, name_input, sizeof(name_input),
                       name_edit_mode);

            const bool submitted =
                GuiButton({FIELD_X, 356, FIELD_WIDTH, FIELD_HEIGHT}, "Continue") ||
                IsKeyPressed(KEY_ENTER);

            if (submitted) {
                const std::string candidate = trim(name_input);

                if (candidate.empty()) {
                    name_error = "Please enter a username";
                } else {
                    try {
                        const auto existing = database.find_player(candidate);
                        const Player player = existing.has_value()
                                                  ? existing.value()
                                                  : database.create_player(candidate, candidate);

                        player_name = player.name;
                        name_error.clear();
                        name_submitted = true;
                        name_edit_mode = false;

                        auto next_word = dictionary.fetch_random_word();
                        if (next_word.has_value()) {
                            current_word = next_word->load_scrambled();
                        }

                        application_state.emplace(dictionary, player_name, database);
                    } catch (std::exception& e) {
                        name_error = e.what();
                    }
                }
            }

            if (!name_error.empty()) {
                draw_centered_label(name_error.c_str(), 410);
            }
        } else {
            draw_centered_label(TextFormat("Welcome, %s!", player_name.c_str()), 220, 24);

            if (current_word.has_value()) {
                draw_centered_label("Unscramble this word:", 280);
                draw_centered_label(current_word->scrambled.c_str(), 320, 28);
            } else {
                draw_centered_label("No words available", 300);
            }

            if (GuiButton({FIELD_X, 400, FIELD_WIDTH, FIELD_HEIGHT}, "New Word")) {
                auto next_word = dictionary.fetch_random_word();
                if (next_word.has_value()) {
                    current_word = next_word->load_scrambled();
                }
            }

            if (GuiButton({FIELD_X, 456, FIELD_WIDTH, FIELD_HEIGHT}, "Sign Out")) {
                name_submitted = false;
                name_edit_mode = true;
                name_input[0] = '\0';
                player_name.clear();
                current_word.reset();
                application_state.reset();
            }
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
