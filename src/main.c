#include <stdio.h>
/* main.c - program entry point */
#include "raylib.h"
#include "game.h"

int main(void)
{
    // Create the game window.
    InitWindow(SCREEN_W, SCREEN_H,
               "The Verdict - Case File 05: The Last Piece");

    // Automatically enter fullscreen.
    ToggleFullscreen();

    // Configure the game.
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    // Find the assets folder.
    ChangeDirectory(GetApplicationDirectory());

    // Initialize game state.
    GameState game;
    initializeGame(&game);

    // Load the main menu background.
    game.menuBackground = LoadTexture(
    "C:/Users/ASUS/OneDrive/The Verdict/assets/background/mainmenu.png"
);



    // Initialize background music.
    InitAudioDevice();

    Music bgm = LoadMusicStream("assets/music/bgm.mp3");
    SetMusicVolume(bgm, 0.35f);
    PlayMusicStream(bgm);

    // Create the virtual game screen.
    RenderTexture2D gameCanvas = LoadRenderTexture(SCREEN_W, SCREEN_H);
    SetTextureFilter(gameCanvas.texture, TEXTURE_FILTER_BILINEAR);

    // Main game loop.
    while (!WindowShouldClose() && !game.shouldQuit)
    {
        if (IsKeyPressed(KEY_F11))
        {
            ToggleFullscreen();
        }


        
        UpdateMusicStream(bgm);

        BeginTextureMode(gameCanvas);
            ClearBackground((Color){20, 24, 32, 255});
            updateAndDraw(&game);
        EndTextureMode();

        // Calculate scaling.
        float scaleX = (float)GetScreenWidth() / SCREEN_W;
        float scaleY = (float)GetScreenHeight() / SCREEN_H;
        float scale = (scaleX < scaleY) ? scaleX : scaleY;

        float width = SCREEN_W * scale;
        float height = SCREEN_H * scale;

        float offsetX = (GetScreenWidth() - width) / 2.0f;
        float offsetY = (GetScreenHeight() - height) / 2.0f;

        // Display the scaled game.
        BeginDrawing();
            ClearBackground(BLACK);

            DrawTexturePro(
                gameCanvas.texture,
                (Rectangle){0, 0, SCREEN_W, -SCREEN_H},
                (Rectangle){offsetX, offsetY, width, height},
                (Vector2){0, 0},
                0.0f,
                WHITE
            );
        EndDrawing();
    }

    // Clean up resources.
    UnloadRenderTexture(gameCanvas);
    UnloadTexture(game.menuBackground);

    StopMusicStream(bgm);
    UnloadMusicStream(bgm);
    CloseAudioDevice();

    CloseWindow();

    return 0;
}
