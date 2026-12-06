#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#define RAYGUI_STYLE_PROPS_IMPLEMENTATION
#include "cyber_style.h"

int main() {
    InitWindow(1000, 700, "Fixr");

    SetTargetFPS(60);

    // Load Cyber Style
    GuiLoadStyleCyber();

    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));

        GuiButton({ 400, 300, 200, 40 }, "Hello Cyber!");

        EndDrawing();
    }

    CloseWindow();

    return 0;
}