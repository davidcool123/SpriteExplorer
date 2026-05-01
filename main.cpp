#include "raylib.h"

const int SCREEN_W = 960;
const int SCREEN_H = 640;

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Sprite Explorer");
    SetTargetFPS(60);

    Texture2D background = LoadTexture("assets/background.png");
    Texture2D hero = LoadTexture("assets/hero.png");

    int frameWidth = 32;
    int frameHeight = 32;
    int totalFrames = 4;

    float frameTimer = 0.0f;
    float frameSpeed = 0.12f;
    int currentFrame = 0;

    float heroX = 440.0f;
    float heroY = 300.0f;
    float heroSpeed = 200.0f;
    bool moving = false;
    bool facingRight = true;

    while (!WindowShouldClose()) {
        float delta = GetFrameTime();

        moving = false;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) { heroX += heroSpeed * delta; moving = true; facingRight = true; }
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  { heroX -= heroSpeed * delta; moving = true; facingRight = false; }
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  { heroY += heroSpeed * delta; moving = true; }
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    { heroY -= heroSpeed * delta; moving = true; }

        if (heroX < 0) heroX = 0;
        if (heroX > SCREEN_W - frameWidth) heroX = SCREEN_W - frameWidth;
        if (heroY < 0) heroY = 0;
        if (heroY > SCREEN_H - frameHeight) heroY = SCREEN_H - frameHeight;

        if (moving) {
            frameTimer += delta;
            if (frameTimer >= frameSpeed) {
                frameTimer = 0.0f;
                currentFrame = (currentFrame + 1) % totalFrames;
            }
        } else {
            currentFrame = 0;
            frameTimer = 0.0f;
        }

        // === DRAW ===
        BeginDrawing();
        ClearBackground(BLACK);

        int tileW = background.width;
        int tileH = background.height;
        for (int y = 0; y < SCREEN_H; y += tileH) {
            for (int x = 0; x < SCREEN_W; x += tileW) {
                DrawTexture(background, x, y, WHITE);
            }
        }

        Rectangle srcRect = {
            (float)(currentFrame * frameWidth),
            0.0f,
            facingRight ? (float)frameWidth : -(float)frameWidth,
            (float)frameHeight
        };
        Vector2 heroPos = {heroX, heroY};
        DrawTextureRec(hero, srcRect, heroPos, WHITE);

        DrawRectangle(0, 0, SCREEN_W, 40, {0, 0, 0, 140});
        DrawText("Sprite Explorer", 10, 10, 24, WHITE);
        DrawFPS(SCREEN_W - 80, 10);

        EndDrawing();
    }

    UnloadTexture(background);
    UnloadTexture(hero);
    CloseWindow();
    return 0;
}