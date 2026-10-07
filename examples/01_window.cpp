#include "raylib.h"

int main()
{
    const int screenWidth = 1080;
    const int screenHeight = 720;

    InitWindow(screenWidth, screenHeight, "Lesson 1: Window");
    SetTargetFPS(60);

    float x = 100.0f;
    float y = 100.0f;

    float vx = 300.0f;
    float vy = 200.0f;

    const float r = 20.0f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        x += vx * dt;
        y += vy * dt;

        if (x - r < 0.0f && vx < 0.0f)
        {
            x = r;
            vx = -vx;
        }
        if (x + r > screenWidth && vx > 0.0f)
        {
            x = screenWidth - r;
            vx = -vx;
        }
        if (y - r < 0.0f && vy < 0.0f)
        {
            y = r;
            vy = -vy;
        }
        if (y + r > screenHeight && vy > 0.0f)
        {
            y = screenHeight - r;
            vy = -vy;
        }
        BeginDrawing();
        ClearBackground(BLACK);
        Vector2 pos = {x, y};
        DrawCircleV(pos, r, SKYBLUE);
        DrawText(TextFormat("x: %.1f  y: %.1f", x, y), 10, 10, 20, WHITE);
        DrawText("Parco Lee !!!!!!", screenWidth / 2 - 100, screenHeight / 2 - 50, 30, VIOLET);
        DrawText("Press ESC to close the window.", screenWidth / 2 - 150, screenHeight / 2 + 50, 20, GRAY);
        // DrawCircle(x, y, r, SKYBLUE);
        DrawFPS(10, 40);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}