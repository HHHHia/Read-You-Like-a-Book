#include "raylib.h"

int main()
{
    const int screenWidth = 960;
    const int screenHeight = 540;

    InitWindow(screenWidth, screenHeight, "Lesson 1: Window");
    SetTargetFPS(60);

    int x = screenWidth / 2;
    int y = screenHeight / 2;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        // ClearBackground(RAYWHITE);
        DrawText("Parco Lee !!!!!!", 250, 180, 30, VIOLET);
        DrawText("Press ESC to close the window.", 245, 230, 20, GRAY);
        DrawCircle(x, y, 50, BROWN);
        EndDrawing();

        if (x < screenWidth - 50)
            x += 2;
        if (x >= screenWidth - 50)
            x = 0;
        if (y < screenHeight - 50)
            y += 2;
        if (y >= screenHeight - 50)
            y = 0;
    }

    CloseWindow();
    return 0;
}