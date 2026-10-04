#include "raylib.h"

int main()
{
    InitWindow(800, 450, "raylib test");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Hello, raylib!", 280, 200, 30, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}