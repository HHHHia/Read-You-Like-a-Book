#include "raylib.h"

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 450;
    const int playerSize = 36;
    const float playerSpeed = 240.0f;

    float playerX = 100.0f;
    float playerY = 200.0f;

    InitWindow(screenWidth, screenHeight, "Lesson 3: Keyboard");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        const float deltaTime = GetFrameTime();

        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
            playerX += playerSpeed * deltaTime;
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
            playerX -= playerSpeed * deltaTime;
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
            playerY += playerSpeed * deltaTime;
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
            playerY -= playerSpeed * deltaTime;

        if (playerX < 0.0f)
            playerX = 0.0f;
        if (playerY < 0.0f)
            playerY = 0.0f;
        if (playerX > screenWidth - playerSize)
            playerX = static_cast<float>(screenWidth - playerSize);
        if (playerY > screenHeight - playerSize)
            playerY = static_cast<float>(screenHeight - playerSize);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Move with arrow keys or WASD", 20, 20, 24, DARKGRAY);
        DrawRectangle(
            static_cast<int>(playerX),
            static_cast<int>(playerY),
            playerSize,
            playerSize,
            BLUE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}