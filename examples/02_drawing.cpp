#include "raylib.h"

int main()
{
    const int screenWidth = 900;
    const int screenHeight = 500;

    InitWindow(screenWidth, screenHeight, "Lesson 2: Drawing");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("A scene made from simple shapes", 20, 20, 28, DARKGRAY);

        DrawCircle(730, 105, 45, GOLD);
        DrawRectangle(0, 360, screenWidth, 140, DARKGREEN);

        DrawRectangle(160, 190, 220, 170, LIGHTGRAY);
        DrawTriangle(
            Vector2{150, 190},
            Vector2{270, 80},
            Vector2{390, 190},
            RED);
        DrawRectangle(245, 260, 50, 100, DARKBLUE);
        DrawRectangle(185, 220, 45, 45, SKYBLUE);
        DrawRectangle(310, 220, 45, 45, SKYBLUE);

        DrawText("House", 235, 375, 20, RAYWHITE);
        DrawText("The top-left corner is (0, 0).", 20, 55, 20, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}