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
  

    // Load the backgrounds.
    game.menuBackground = LoadTexture(
    "assets/background/mainmenu.png");

    game.crimeSceneBackground =
    LoadTexture("assets/background/crimescene_0_0.png");

    game.interviewBackground = LoadTexture("assets/background/interviewBackground.png");

    game.caseSelectBackground =
    LoadTexture("assets/background/CaseSelection.png");

    game.caseBriefingBackground =
    LoadTexture("assets/background/caseBriefingBG.png");

    game.caseMenuBackground =
    LoadTexture("assets/background/caseMenuBG.png");

    game.caseAccuseBackground = 
    LoadTexture("assets/background/caseAccuseBG.png");

    game.caseDetectiveNotebookBackground = 
    LoadTexture("assets/background/caseNotebookBG.png");
    
    game.caseLabBackground = 
    LoadTexture("assets/background/caseLabBG.png");

    game.goodEndingBackground = 
    LoadTexture("assets/background/goodEndingBG.png");

    game.partialEndingBackground = 
    LoadTexture("assets/background/partialEndingBG.png");

    game.badEndingBackground = 
    LoadTexture("assets/background/badEndingBG.png");


    // Load suspect portraits.
    game.suspectPortraits[0] =
    LoadTexture("assets/Suspects/Eleanor.png");

    game.suspectPortraits[1] =
    LoadTexture("assets/Suspects/Richard.png");

    game.suspectPortraits[2] =
    LoadTexture("assets/Suspects/Victoria.png");

    game.suspectPortraits[3] =
    LoadTexture("assets/Suspects/Thomas.png");

    game.suspectPortraits[4] =
    LoadTexture("assets/Suspects/Adrian.png");

   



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

    StopMusicStream(bgm);
    UnloadMusicStream(bgm);
    CloseAudioDevice();

UnloadTexture(game.menuBackground);
UnloadTexture(game.crimeSceneBackground);
UnloadTexture(game.caseSelectBackground);
UnloadTexture(game.caseMenuBackground);
UnloadTexture(game.interviewBackground);
UnloadTexture(game.caseBriefingBackground);
UnloadTexture(game.caseAccuseBackground);
UnloadTexture(game.caseDetectiveNotebookBackground);
UnloadTexture(game.caseLabBackground);
UnloadTexture(game.goodEndingBackground);
UnloadTexture(game.partialEndingBackground);
UnloadTexture(game.badEndingBackground);


// Unload suspect portraits.
for (int i = 0; i < TOTAL_SUSPECTS; i++)
{
    if (game.suspectPortraits[i].id != 0)
    {
        UnloadTexture(game.suspectPortraits[i]);
    }
}

    CloseWindow();

    return 0;
}



// TraceLog(LOG_INFO, "Interview background loaded: %d x %d",
//          game.interviewBackground.width,
//          game.interviewBackground.height);


//     printf("Crime scene: %d x %d\n",
//        game.crimeSceneBackground.width,
//        game.crimeSceneBackground.height);