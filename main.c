#include "raylib.h"

int main(void)
{
    InitWindow(800, 600, "Star Wars Tower Defense");

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Ca marche !", 300, 280, 30, YELLOW);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}