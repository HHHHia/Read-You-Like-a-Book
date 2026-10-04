#include "raylib.h"

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 500;
    const int playerSize = 36;
    const int targetSize = 26;
    const float playerSpeed = 240.0f;

    float playerX = 70.0f;
    float playerY = 220.0f;
    int score = 0;
    Rectangle target = {600, 230, targetSize, targetSize};

    InitWindow(screenWidth, screenHeight, "Lesson 4: Collect the target");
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

        const Rectangle player = {
            playerX,
            playerY,
            static_cast<float>(playerSize),
            static_cast<float>(playerSize)};

        if (CheckCollisionRecs(player, target))
        {
            score++;
            target.x = static_cast<float>(GetRandomValue(20, screenWidth - targetSize - 20));
            target.y = static_cast<float>(GetRandomValue(60, screenHeight - targetSize - 20));
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText(TextFormat("Score: %i", score), 20, 20, 28, DARKGRAY);
        DrawText("Collect the yellow square!", 20, 58, 20, GRAY);
        DrawRectangle(
            static_cast<int>(player.x),
            static_cast<int>(player.y),
            playerSize,
            playerSize,
            BLUE);
        DrawRectangleRec(target, GOLD);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}