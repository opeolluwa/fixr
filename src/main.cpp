#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#define RAYGUI_STYLE_PROPS_IMPLEMENTATION
#include "Dictionary.h"
#include "State.h"
#include "cyber_style.h"
#include "Scrabble.h"

#include <iostream>
#include <ostream>

using scrabble::Dictionary;
using scrabble::Word;
using scrabble::state::State;

int main() {
    InitWindow(1000, 700, WINDOW_TITLE);
    SetTargetFPS(60);

    Dictionary dictionary{};
    try {
        dictionary.load_words();
    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
    // Load Cyber Style
    GuiLoadStyleCyber();

    // init the state
    Database database{"application.db"};
    State application_state(dictionary, "alex", database);
    auto next_word = dictionary.fetch_random_word();
    // Word word{next_word.has_value() ? next_word.value() : Word::empty()};

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
        GuiButton({400, 300, 200, 40}, "Hello Cyber!");
        EndDrawing();
    }

    CloseWindow();

    return 0;
}