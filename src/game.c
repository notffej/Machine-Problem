/* ============================================================================
 *  game.c - the brain of the game: one function per screen, plus the ending
 *  logic. main.c calls updateAndDraw() every frame, which picks the screen.
 * ========================================================================= */
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "ui.h"
#include <ctype.h>


#define TXT 20

/* ------------------------------------------------------------------ helpers */

static Vector2 getVirtualMousePosition(void)
{
    float scaleX = (float)GetScreenWidth() / SCREEN_W;
    float scaleY = (float)GetScreenHeight() / SCREEN_H;
    float scale = (scaleX < scaleY) ? scaleX : scaleY;

    float width = SCREEN_W * scale;
    float height = SCREEN_H * scale;

    float offsetX = (GetScreenWidth() - width) / 2.0f;
    float offsetY = (GetScreenHeight() - height) / 2.0f;

    Vector2 mouse = GetMousePosition();

    return (Vector2){
        (mouse.x - offsetX) / scale,
        (mouse.y - offsetY) / scale
    };
}

int countClues(const GameState *g)
{
    int n = 0;
    for (int i = 0; i < TOTAL_CLUES; i++) n += g->clues[i].collected;
    return n;
}

int countAnalyzed(const GameState *g)
{
    int n = 0;
    for (int i = 0; i < TOTAL_CLUES; i++) n += g->clues[i].analyzed;
    return n;
}

static int allSuspectsQuestioned(const GameState *g)
{
    for (int i = 0; i < TOTAL_SUSPECTS; i++)
    {
        if (g->suspects[i].questioned < QUESTIONS_PER)
            return 0;
    }

    return 1;
}

static EndingType evaluateEnding(const GameState *g)
{
    /* Wrong accusation */
    if (g->accused != CULPRIT_INDEX)
        return ENDING_BAD;

    /* Correct accusation, but incomplete investigation */
    if (countClues(g) != TOTAL_CLUES ||
        countAnalyzed(g) != TOTAL_CLUES ||
        !allSuspectsQuestioned(g))
    {
        return ENDING_PARTIAL;
    }

    /* Correct accusation and complete investigation */
    return ENDING_GOOD;
}

static void drawEndingBackground(Texture2D background)
{
    if (background.id != 0)
    {
        DrawTexturePro(
            background,
            (Rectangle){
                0, 0,
                (float)background.width,
                (float)background.height
            },
            (Rectangle){0, 0, SCREEN_W, SCREEN_H},
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
    }
    else
    {
        ClearBackground(BLACK);
    }
}

static void resetToMainMenu(GameState *g)
{
    // Save all loaded backgrounds.
    Texture2D savedMenu = g->menuBackground;
    Texture2D savedCrime = g->crimeSceneBackground;
    Texture2D savedInterview = g->interviewBackground;
    Texture2D savedCaseSelect = g->caseSelectBackground;
    Texture2D savedBriefing = g->caseBriefingBackground;
    Texture2D savedAccuse = g->caseAccuseBackground;
    Texture2D savedNotebook = g->caseDetectiveNotebookBackground;
    Texture2D savedLab = g->caseLabBackground;
    Texture2D savedCaseMenu = g->caseMenuBackground;
    Texture2D savedGood = g->goodEndingBackground;
    Texture2D savedPartial = g->partialEndingBackground;
    Texture2D savedBad = g->badEndingBackground;

    Texture2D savedPortraits[TOTAL_SUSPECTS];

    for (int i = 0; i < TOTAL_SUSPECTS; i++)
        savedPortraits[i] = g->suspectPortraits[i];

    // Reset the gameplay data.
    initializeGame(g);

    // Restore the loaded backgrounds.
    g->menuBackground = savedMenu;
    g->crimeSceneBackground = savedCrime;
    g->interviewBackground = savedInterview;
    g->caseSelectBackground = savedCaseSelect;
    g->caseBriefingBackground = savedBriefing;
    g->caseAccuseBackground = savedAccuse;
    g->caseDetectiveNotebookBackground = savedNotebook;
    g->caseLabBackground = savedLab;
    g->caseMenuBackground = savedCaseMenu;
    g->goodEndingBackground = savedGood;
    g->partialEndingBackground = savedPartial;
    g->badEndingBackground = savedBad;

    // Restore the suspect portraits.
    for (int i = 0; i < TOTAL_SUSPECTS; i++)
        g->suspectPortraits[i] = savedPortraits[i];

    g->screen = SCREEN_MENU;
}


/* ---------------------------------------------------------- simple screens */




static void screenMenu(GameState *g)
{
    DrawTexturePro(
        g->menuBackground,
        (Rectangle){
            0, 0,
            (float)g->menuBackground.width,
            (float)g->menuBackground.height
        },
        (Rectangle){0, 0, SCREEN_W, SCREEN_H},
        (Vector2){0, 0},
        0.0f,
        WHITE
    );

    DrawText("THE VERDICT", 360, 30, 40, GOLD);
    DrawText("A DETECTIVE MYSTERY GAME", 340, 110, 24, LIGHTGRAY);
    DrawText("A suspicious death has occurred.", 340, 170, TXT, RAYWHITE);
    DrawText("The police need your help solving it.", 340, 196, TXT, RAYWHITE);

    if (drawButton(BTN(350, 260, 300, 50), "Start New Case"))
    {
        g->detective_name[0] = '\0';
        g->name_length = 0;
        g->screen = SCREEN_NAME_INPUT;
    }

    if (drawButton(BTN(350, 325, 300, 50), "Load Game"))
    {
        if (loadGame(g))
        {
            g->screen = SCREEN_CASE_MENU;
        }
        else
        {
            TraceLog(LOG_WARNING, "No valid saved game found.");
        }
    }

    if (drawButton(BTN(350, 390, 300, 50), "Instructions"))
    {
        g->screen = SCREEN_INSTRUCTIONS;
    }

    if (drawButton(BTN(350, 455, 300, 50), "Exit Game"))
    {
        g->shouldQuit = 1;
    }
}


static void screenInstructions(GameState *g)
{
    drawHeader("INSTRUCTIONS");
    int y = 100;
    y = drawTextWrapped("You are the detective. Click an option to choose it.", 60, y, 880, TXT, RAYWHITE);
    y = drawTextWrapped("1. Investigate the crime scene and click each of the 6 objects to collect it.",
                        60, y + 10, 880, TXT, RAYWHITE);
    y = drawTextWrapped("2. Question every suspect. Compare their alibis with each other and with the evidence.",
                        60, y + 10, 880, TXT, RAYWHITE);
    y = drawTextWrapped("3. Once all 6 pieces of evidence are collected, the Laboratory unlocks. Analysis "
                        "reveals what each clue really means. Some clues are misleading.",
                        60, y + 10, 880, TXT, RAYWHITE);
    y = drawTextWrapped("4. Review the Detective Notebook to cross-reference clues, lab results and statements.",
                        60, y + 10, 880, TXT, RAYWHITE);
    y = drawTextWrapped("5. When you are ready, accuse a suspect. No single clue is enough: your ending "
                        "depends on who you accuse and how thoroughly you investigated.",
                        60, y + 10, 880, TXT, RAYWHITE);
    if (drawButton(BTN(350, 560, 300, 50), "Back")) g->screen = SCREEN_MENU;
}

/**
 * Handles keyboard input for the detective name.
 * Accepts letters and spaces, supports backspace,
 * and confirms the name when ENTER is pressed.
 *
 * Parameters: GameState *g - pointer to the current game state
 * Returns: void
 */
static void handle_name_input(GameState *g)
{
    int key = GetCharPressed();

    while (key > 0)
    {
        if (key < 128 &&
            (isalpha((unsigned char)key) || key == ' ') &&
            g->name_length < 49)
        {
            /* Prevent leading and consecutive spaces. */
            if (key != ' ' ||
                (g->name_length > 0 &&
                 g->detective_name[g->name_length - 1] != ' '))
            {
                if (g->name_length == 0 ||
                    g->detective_name[g->name_length - 1] == ' ')
                {
                    g->detective_name[g->name_length] =
                        (char)toupper((unsigned char)key);
                }
                else
                {
                    g->detective_name[g->name_length] =
                        (char)tolower((unsigned char)key);
                }

                g->name_length++;
                g->detective_name[g->name_length] = '\0';
            }
        }

        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && g->name_length > 0)
    {
        g->name_length--;
        g->detective_name[g->name_length] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER) && g->name_length > 0)
    {
        /* Remove a trailing space, if present. */
        if (g->detective_name[g->name_length - 1] == ' ')
        {
            g->name_length--;
            g->detective_name[g->name_length] = '\0';
        }

        if (g->name_length > 0)
        {
            g->screen = SCREEN_CASE_SELECT;
        }
    }
}

/**
 * Displays the detective name-entry screen.
 *
 * Parameters: GameState *g - pointer to the current game state
 * Returns: void
 */

static void screenNameInput(GameState *g)
{
     DrawTexturePro(
        g->caseSelectBackground,
        (Rectangle){
            0, 0,
            (float)g->caseSelectBackground.width,
            (float)g->caseSelectBackground.height
        },
        (Rectangle){0, 0, SCREEN_W, SCREEN_H},
        (Vector2){0, 0},
        0.0f,
        WHITE
    );

    

    /* TITLE */
    DrawText("THE VERDICT", 350, 65, 42, GOLD);
    DrawText("BEFORE WE BEGIN...", 390, 165, 22, LIGHTGRAY);

    /* NAME LABEL */
    DrawText("ENTER YOUR DETECTIVE NAME:",
             330, 235, 22, RAYWHITE);

    /* NAME INPUT BOX */
    DrawRectangle(300, 285, 400, 60, DARKGRAY);
    DrawRectangleLines(300, 285, 400, 60, GOLD);

    DrawText(g->detective_name, 320, 303, 25, WHITE);

    /* INPUT INSTRUCTIONS */
    DrawText("TYPE YOUR NAME AND PRESS ENTER",
             340, 365, 17, LIGHTGRAY);

    DrawText("BACKSPACE: DELETE CHARACTER",
             365, 390, 15, GRAY);

    /* CONTINUE BUTTON */
    if (drawButton(BTN(350, 450, 300, 50), "CONTINUE"))
    {
        if (g->name_length > 0)
        {
            /* Remove trailing spaces. */
            while (g->name_length > 0 &&
                   g->detective_name[g->name_length - 1] == ' ')
            {
                g->name_length--;
                g->detective_name[g->name_length] = '\0';
            }

            if (g->name_length > 0)
                g->screen = SCREEN_CASE_SELECT;
        }
    }

    /* BACK BUTTON */
    if (drawButton(BTN(350, 565, 300, 45),
                   "BACK TO MAIN MENU"))
    {
        g->screen = SCREEN_MENU;
    }
}
static void screenCaseSelect(GameState *g)
{

     DrawTexturePro(
        g->caseSelectBackground,
        (Rectangle){
            0, 0,
            (float)g->caseSelectBackground.width,
            (float)g->caseSelectBackground.height
        },
        (Rectangle){0, 0, SCREEN_W, SCREEN_H},
        (Vector2){0, 0},
        0.0f,
        WHITE
    );

    
    DrawText("CASE SELECTION", 320, 60, 40, RAYWHITE);
    DrawText("Select a case to play.", 60, 100, TXT, RAYWHITE);
    DrawText(
    TextFormat("DETECTIVE: %s", g->detective_name),
    60, 140, 20, GOLD);
    if (drawButton(BTN(350, 200, 300, 50), "Case File 05: The Last Piece")) {
        loadCaseData(g);
        g->screen = SCREEN_BRIEFING;
    }

    
    if (drawButton(BTN(350, 560, 300, 50), "Back")) g->screen = SCREEN_MENU;
}

static void screenBriefing(GameState *g)
{

    DrawTexturePro(
        g->caseBriefingBackground,
        (Rectangle){
            0, 0,
            (float)g->caseBriefingBackground.width,
            (float)g->caseBriefingBackground.height
        },
        (Rectangle){0, 0, SCREEN_W, SCREEN_H},
        (Vector2){0, 0},
        0.0f,
        WHITE
    );

    DrawText("CASE BRIEFING", 360, 30, 40, RAYWHITE);

    DrawText("CASE FILE 05: THE LAST PIECE", 160, 95, 24, GOLD);
    DrawText("VICTIM: Alexander Whitmore", 160, 140, TXT, RAYWHITE);
    DrawText("LOCATION: Whitmore Estate, private study", 160, 172, TXT, RAYWHITE);
    DrawText("TIME DISCOVERED: 10:00 PM", 160, 204, TXT, RAYWHITE);
    DrawText("DIFFICULTY: Easy", 160, 236, TXT, RED);

    int y = 265;
    y = drawTextWrapped("   Alexander Whitmore, a wealthy collector of historical artifacts, was found dead "
                        "in his private study. Pieces of physical evidence were left in the room.",
                        160, y, 720, TXT, RAYWHITE);

    y = drawTextWrapped("   Five people were present at the estate that evening. Each one is hiding something, "
                        "but only one of them is a murderer.",
                        160, y + 12, 720, TXT, RAYWHITE);

    y = drawTextWrapped("   No single clue will name the killer. Investigate the scene, question the suspects, "
                        "run laboratory analysis, and connect the evidence.",
                        160, y + 12, 720, TXT, RAYWHITE);

    DrawText(TextFormat("Good luck, Detective %s!", g->detective_name), 160, y + 20, TXT, GOLD);

    
    if (drawButton(BTN(350, 560, 300, 50), "Continue")) g->screen = SCREEN_CASE_MENU;
}


static void screenCaseMenu(GameState *g)
{
    DrawTexturePro(
        g->caseMenuBackground,
        (Rectangle){
            0, 0,
            (float)g->caseMenuBackground.width,
            (float)g->caseMenuBackground.height
        },
        (Rectangle){0, 0, SCREEN_W, SCREEN_H},
        (Vector2){0, 0},
        0.0f,
        WHITE
    );

    char buf[96];
    int unlocked = (countClues(g) == TOTAL_CLUES);

    DrawText("CASE MENU", 360, 30, 40, RAYWHITE);

    snprintf(
        buf, sizeof buf,
        "Clues collected: %d/%d      Lab analyses: %d/%d",
        countClues(g), TOTAL_CLUES,
        countAnalyzed(g), TOTAL_CLUES
    );

    DrawText(buf, 60, 90, TXT, LIGHTGRAY);

    if (drawButton(BTN(350, 115, 300, 45), "Investigate Crime Scene"))
        g->screen = SCREEN_CRIME_SCENE;

    if (drawButton(BTN(350, 170, 300, 45), "Question Suspects"))
        g->screen = SCREEN_SUSPECTS;

    if (drawButton(BTN(350, 225, 300, 45),
                   unlocked ? "Laboratory Analysis" : "Laboratory (locked)")
        && unlocked)
    {
        g->labSel = -1;
        g->screen = SCREEN_LAB;
    }

    if (drawButton(BTN(350, 280, 300, 45), "Detective Notebook"))
    {
        g->nbTab = 0;
        g->nbSel = 0;
        g->screen = SCREEN_NOTEBOOK;
    }

    if (drawButton(BTN(350, 335, 300, 45), "Accuse a Suspect"))
        g->screen = SCREEN_ACCUSE;

    if (drawButton(BTN(350, 390, 300, 45), "Save Game"))
        saveGame(g);

    if (drawButton(BTN(350, 445, 300, 45), "Back"))
        g->screen = SCREEN_CASE_SELECT;

    if (!unlocked)
    {
        DrawText(
            "Collect all pieces of evidence to unlock the laboratory.",
            290, 515, 18, LIGHTGRAY
        );
    }
}

/* ------------------------------------------------------------- crime scene */


static void screenCrimeScene(GameState *g)
{
    // Draw the complete crime scene background.
    DrawTexturePro(
        g->crimeSceneBackground,
        (Rectangle){
            0, 0,
            (float)g->crimeSceneBackground.width,
            (float)g->crimeSceneBackground.height
        },
        (Rectangle){0, 0, SCREEN_W, SCREEN_H},
        (Vector2){0, 0},
        0.0f,
        WHITE
    );

    DrawText("CRIME SCENE", 360, 30, 40, RAYWHITE);
    DrawText("Click an object to inspect it.", 60, 85, TXT, LIGHTGRAY);

    // Invisible clickable areas for the six evidence items.
   Rectangle evidenceBounds[TOTAL_CLUES] = {
    {195, 408, 78, 65},   // 0 - Burned Letter (left side)
    {738, 400, 76, 55},   // 1 - Broken Pocket Watch (right side)
    {640, 334, 68, 50},   // 2 - Cracked Wax Cylinder.)
    {435, 530, 92, 20},   // 3 - Brass Key (bottom center)
    {862, 548, 125, 75},  // 4 - Torn Notebook Page (bottom right)
    {742, 496, 102, 97}   // 5 - Dark Fabric Fiber (right side)
};
    Vector2 mouse = getVirtualMousePosition();

    for (int i = 0; i < TOTAL_CLUES; i++)
    {
        Rectangle bounds = evidenceBounds[i];

        // Detect clicks without drawing evidence images.
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(mouse, bounds))
        {
            g->selected = i;
            g->newClue = !g->clues[i].collected;
            g->clues[i].collected = 1;
            g->screen = SCREEN_EVIDENCE;
        }

        // Show whether the clue has already been collected.
        // Remove this indicator if you want a completely clean scene.
    }

    if (drawButton(BTN(350, 560, 300, 50),
                   "Return to Case Menu"))
    {
        g->screen = SCREEN_CASE_MENU;
    }
}



/* -------------------------------------------------------------- evidence */

static void screenEvidence(GameState *g)
{
    if (g->selected < 0 || g->selected >= TOTAL_CLUES)
        return;

    Evidence *e = &g->clues[g->selected];

    DrawText("EVIDENCE DETAILS", 330, 30, 40, GOLD);

    DrawText(e->name, 60, 110, 28, GOLD);

    DrawText("OBSERVATION:", 60, 165, TXT, LIGHTGRAY);
    int y = drawTextWrapped(e->description, 60, 195, 880, TXT, RAYWHITE);

    if (e->analyzed)
    {
        DrawText("LABORATORY RESULT:", 60, y + 20, TXT, SKYBLUE);
        drawTextWrapped(e->analysis, 60, y + 50, 880, TXT, RAYWHITE);
    }
    else
    {
        DrawText("Laboratory analysis pending.", 60, y + 20, TXT, LIGHTGRAY);
    }

    if (g->newClue)
    {
        DrawText("NEW EVIDENCE COLLECTED!", 60, 520, TXT, GREEN);
    }

    if (drawButton(BTN(350, 570, 300, 50), "Return to Crime Scene"))
    {
        g->newClue = 0;
        g->screen = SCREEN_CRIME_SCENE;
    }
}



/* --------------------------------------------------------------- suspects */

static void screenSuspects(GameState *g)
{
    // Display the interview background.
    DrawTexturePro(
        g->interviewBackground,
        (Rectangle){
            0, 0,
            (float)g->interviewBackground.width,
            (float)g->interviewBackground.height
        },
        (Rectangle){0, 0, SCREEN_W, SCREEN_H},
        (Vector2){0, 0},
        0.0f,
        WHITE
    );
    DrawText("SUSPECT INTERVIEWS",260, 30, 40, GOLD);
    for (int i = 0; i < TOTAL_SUSPECTS; i++) {
        char label[120];
        snprintf(label, sizeof label, "%s%s", g->suspects[i].name,
                 g->suspects[i].questioned ? "  (interviewed)" : "");
        if (drawButton(BTN(330, 100 + i * 80, 340, 48), label)) {
            g->selected = i;
            g->selectedQ = -1;
            g->screen = SCREEN_INTERVIEW;
        }
        DrawText(g->suspects[i].role, 345, 100 + i * 80 + 52, 16, LIGHTGRAY);
    }
    if (drawButton(BTN(350, 560, 300, 50), "Return to Case Menu")) g->screen = SCREEN_CASE_MENU;
}


static void screenInterview(GameState *g)
{
    // Display the interview background.
    DrawTexturePro(
        g->interviewBackground,
        (Rectangle){
            0, 0,
            (float)g->interviewBackground.width,
            (float)g->interviewBackground.height
        },
        (Rectangle){0, 0, SCREEN_W, SCREEN_H},
        (Vector2){0, 0},
        0.0f,
        WHITE
    );

    Suspect *s = &g->suspects[g->selected];
    char buf[160];

    // Screen title.
    DrawText("SUSPECT INTERVIEW",  260, 30, 40, GOLD);

   
   // Display Eleanor's portrait.
Texture2D portrait = g -> suspectPortraits[g->selected];

    if (portrait.id != 0)
    {
        Rectangle portraitBounds;

        if (g->selected == 0) // Eleanor
        {
            portraitBounds = (Rectangle){365, 80, 270, 570};
        }
        else if (g->selected == 1) // Richard
        {
            portraitBounds = (Rectangle){250,110,500, 570};
        }
        else if (g->selected == 2) // Victoria
        {
            portraitBounds = (Rectangle){180 , 80, 700, 570};
        }
        else if (g->selected == 3) // Thomas
        {
            portraitBounds = (Rectangle){300, 80,420 , 570};
        }
        else // Adrian
        {
            portraitBounds = (Rectangle){350, 80, 300, 570};
        }

        DrawTexturePro(
            portrait,
            (Rectangle){
                0, 0,
                (float)portrait.width,
                (float)portrait.height
            },
            portraitBounds,
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
    }
    // 2. Suspect name.
    DrawText(
        s->name,
        50, 320,
        24,
        GOLD
    );

    // 3. Suspect alibi.
    DrawText(
        "ALIBI:",
        50, 355,
        TXT,
        LIGHTGRAY
    );

    drawTextWrapped(
        s->alibi,
        50, 380,
        410,
        TXT,
        RAYWHITE
    );

    // 4. Questions section.
    DrawText(
        "ASK A QUESTION:",
        520, 320,
        TXT,
        LIGHTGRAY
    );

    
// 4. Questions section.
DrawText(
    "ASK A QUESTION:",
    520, 320,
    TXT,
    LIGHTGRAY
);

// Display the three questions.
Vector2 mouse = getVirtualMousePosition();

for (int q = 0; q < QUESTIONS_PER; q++)
{
    Rectangle questionBox = {
        500,
        350 + q * 55,
        470,
        48
    };

    // Draw question button.
    DrawRectangleRec(
        questionBox,
        (Color){55, 72, 110, 255}
    );

    DrawRectangleLinesEx(
        questionBox,
        2,
        (Color){140, 165, 205, 255}
    );

    // Automatically wrap long questions.
    drawTextWrapped(
        s->questions[q],
        512,
        questionBox.y + 5,
        446,
        16,
        RAYWHITE
    );

    // Detect mouse click.
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(mouse, questionBox))
    {
        g->selectedQ = q;

        if (!s->asked[q])
        {
            s->asked[q] = 1;
            s->questioned++;
        }
    }
}

    // 5. Display the selected answer.
    if (g->selectedQ >= 0)
    {
        int py = 505;

        DrawRectangle(
            853, 700, 614, 14,
            (Color){35, 42, 60, 255}
        );

        snprintf(
            buf, sizeof buf,
            "%s:", s->name
        );

        DrawText(
            buf,
            530, py + 5,
            16,
            GOLD
        );

        drawTextWrapped(
            s->answers[g->selectedQ],
            530, py + 25,
            410, 16,
            RAYWHITE
        );
    }

    // 6. Return to the suspects screen.
    if (drawButton(
        BTN(350, 590, 300, 45),
        "Back to Suspects"))
    {
        g->screen = SCREEN_SUSPECTS;
    }
}

/* ------------------------------------------------------------- laboratory */

static void screenLab(GameState *g)
{
    DrawTexturePro(
        g->caseLabBackground,
        (Rectangle){
            0, 0,
            (float)g->caseLabBackground.width,
            (float)g->caseLabBackground.height
        },
        (Rectangle){0, 0, SCREEN_W, SCREEN_H},
        (Vector2){0, 0},
        0.0f,
        WHITE
    );

    char buf[64];
    DrawText("LABORATORY ANALYSIS", 360, 30, 40, GOLD);
    DrawText("Select an item to analyze it.", 40, 82, 18, LIGHTGRAY);

    for (int i = 0; i < TOTAL_CLUES; i++) {
        char label[80];
        snprintf(label, sizeof label, "%s%s", g->clues[i].name, g->clues[i].analyzed ? "  [done]" : "");
        if (drawButton(BTN(40, 110 + i * 58, 280, 50), label)) {
            g->labSel = i;
            g->clues[i].analyzed = 1;
        }
    }
    snprintf(buf, sizeof buf, "Analyzed: %d/%d", countAnalyzed(g), TOTAL_CLUES);
    DrawText(buf, 40, 470, TXT, GOLD);

    DrawRectangle(340, 110, 620, 440, (Color){ 35, 42, 60, 255 });
    if (g->labSel < 0) {
        DrawText("No item selected.", 360, 130, TXT, LIGHTGRAY);
    } else {
        const Evidence *e = &g->clues[g->labSel];
        DrawText(e->name, 360, 125, 26, GOLD);
        DrawText("OBSERVATION:", 360, 170, 18, LIGHTGRAY);
        int y = drawTextWrapped(e->description, 360, 196, 580, 18, RAYWHITE);
        drawTextWrapped(e->analysis, 360, y + 20, 580, 18, SKYBLUE);
    }
    if (drawButton(BTN(350, 580, 300, 50), "Return to Case Menu")) g->screen = SCREEN_CASE_MENU;
}

/* --------------------------------------------------------------- notebook */

static void screenNotebook(GameState *g)
{
     DrawTexturePro(
        g->caseDetectiveNotebookBackground,
        (Rectangle){
            0, 0,
            (float)g->caseDetectiveNotebookBackground.width,
            (float)g->caseDetectiveNotebookBackground.height
        },
        (Rectangle){0, 0, SCREEN_W, SCREEN_H},
        (Vector2){0, 0},
        0.0f,
        WHITE
    );

    char buf[96];
    int n = (g->nbTab == 0) ? TOTAL_CLUES : TOTAL_SUSPECTS;

    DrawText("DETECTIVE NOTEBOOK", 360, 30, 40, GOLD);
    if (drawButton(BTN(40, 82, 220, 40), "Collected Evidence")) { g->nbTab = 0; g->nbSel = 0; }
    if (drawButton(BTN(270, 82, 220, 40), "Suspect Statements")) { g->nbTab = 1; g->nbSel = 0; }

    for (int i = 0; i < n; i++) {
        const char *label;
        if (g->nbTab == 0) label = g->clues[i].collected ? g->clues[i].name : "???";
        else               label = g->suspects[i].name;
        if (drawButton(BTN(40, 140 + i * 56, 260, 46), label)) g->nbSel = i;
    }

    DrawRectangle(330, 140, 630, 430, (Color){ 35, 42, 60, 255 });
    if (g->nbTab == 0) {
        const Evidence *e = &g->clues[g->nbSel];
        if (e->collected) {
            DrawText(e->name, 350, 155, 26, GOLD);
            int y = drawTextWrapped(e->description, 350, 195, 590, 18, RAYWHITE);
            if (e->analyzed) drawTextWrapped(e->analysis, 350, y + 12, 590, 18, SKYBLUE);
            else             DrawText("Lab analysis pending.", 350, y + 12, 18, LIGHTGRAY);
        } else {
            DrawText("Not yet discovered.", 350, 155, TXT, LIGHTGRAY);
        }
        snprintf(buf, sizeof buf, "Clues collected: %d/%d     Analyzed: %d/%d",
                 countClues(g), TOTAL_CLUES, countAnalyzed(g), TOTAL_CLUES);
        DrawText(buf, 350, 540, 18, LIGHTGRAY);
    } else {
        const Suspect *s = &g->suspects[g->nbSel];
        if (s->questioned == 0) {
            snprintf(buf, sizeof buf, "You have not interviewed %s yet.", s->name);
            DrawText(buf, 350, 155, TXT, LIGHTGRAY);
        } else {
            int y = 155;
            snprintf(buf, sizeof buf, "SUSPECT: %s", s->name);
            DrawText(buf, 350, y, 24, GOLD);
            y = drawTextWrapped(s->alibi, 350, y + 32, 590, 16, RAYWHITE) + 6;
            for (int q = 0; q < QUESTIONS_PER; q++) {
                if (!s->asked[q]) continue;
                y = drawTextWrapped(s->questions[q], 350, y, 590, 16, SKYBLUE);
                y = drawTextWrapped(s->answers[q], 350, y, 590, 16, RAYWHITE) + 6;
            }
        }
    }
    if (drawButton(BTN(350, 585, 300, 45), "Return to Case Menu")) g->screen = SCREEN_CASE_MENU;
}

/* -------------------------------------------------------------- accusation */

static void screenAccuse(GameState *g)
{
    DrawTexturePro(
        g->caseAccuseBackground,
        (Rectangle){
            0, 0,
            (float)g->caseAccuseBackground.width,
            (float)g->caseAccuseBackground.height
        },
        (Rectangle){0, 0, SCREEN_W, SCREEN_H},
        (Vector2){0, 0},
        0.0f,
        WHITE
    );
    
    char buf[96];
    DrawText("FINAL ACCUSATION", 310, 30, 40, GOLD);
    DrawText("You have reached the end of your investigation.", 60, 85, TXT, RAYWHITE);
    DrawText("Review your evidence carefully before proceeding.", 60, 111, TXT, RAYWHITE);
    snprintf(buf, sizeof buf, "Collected clues: %d/%d     Lab analyses: %d/%d",
             countClues(g), TOTAL_CLUES, countAnalyzed(g), TOTAL_CLUES);
    DrawText(buf, 60, 145, TXT, GOLD);
    DrawText("Who do you believe is responsible?", 60, 180, TXT, RAYWHITE);

    for (int i = 0; i < TOTAL_SUSPECTS; i++) {
        if (drawButton(BTN(330, 215 + i * 60, 340, 50), g->suspects[i].name)) {
            g->accused = i;
            g->endStage = 0;
            g->screen = SCREEN_ENDING;
        }
    }
    if (drawButton(BTN(325, 545, 350, 50), "Cancel and return to Case Menu")) g->screen = SCREEN_CASE_MENU;
}

/* ------------------------------------------------------------------ ending */


static void screenEnding(GameState *g)
{
    EndingType end = evaluateEnding(g);

    char buf[160];

    /* =========================================================
       STAGE 0: FINAL ACCUSATION
       ========================================================= */

    if (g->endStage == 0)
    {
        drawEndingBackground(g->caseAccuseBackground);

        drawHeader("FINAL ACCUSATION");

        snprintf(
            buf,
            sizeof(buf),
            "You have accused %s.",
            g->suspects[g->accused].name
        );

        DrawText(buf, 300, 250, 26, GOLD);

        if (drawButton(BTN(350, 560, 300, 50),
                       "Reveal the Verdict"))
        {
            g->endStage = 1;
        }

        return;
    }

    /* =========================================================
       STAGE 1: ENDING RESULT
       ========================================================= */

    if (g->endStage == 1)
    {
        const char *title;
        const char *message;

        if (end == ENDING_BAD)
        {
            drawEndingBackground(g->badEndingBackground);

            title = "BAD ENDING";

            snprintf(
                buf,
                sizeof(buf),
                "Your accusation against %s is incorrect. "
                "This person is not the culprit. "
                "The real culprit remains unidentified.",
                g->suspects[g->accused].name
            );

            message = buf;
        }
        else if (end == ENDING_PARTIAL)
        {
            drawEndingBackground(g->partialEndingBackground);

            title = "PARTIAL SUCCESS";

            message =
                "Your accusation is correct. "
                "Dr. Adrian Cross is responsible for "
                "Alexander Whitmore's death. "
                "However, your investigation was incomplete. "
                "You have identified the culprit, but you have "
                "not established how or why the crime happened.";
        }
        else
        {
            drawEndingBackground(g->goodEndingBackground);

            title = "GOOD ENDING";

            message =
                "Your investigation is complete. "
                "You identified the culprit, collected every clue, "
                "analyzed the evidence, and questioned every suspect. "
                "You have uncovered the truth behind "
                "Alexander Whitmore's death.";
        }

        DrawText(title, 350, 70, 40, GOLD);

        drawTextWrapped(
            message,
            100, 180, 800, 23, RAYWHITE
        );

        /* Only GOOD ENDING can reveal the full solution. */
        if (end == ENDING_GOOD)
        {
            if (drawButton(BTN(350, 560, 300, 50),
                           "Reveal the Complete Solution"))
            {
                g->endStage = 2;
            }
        }
        else
        {
            /* BAD and PARTIAL end here. */
            if (drawButton(BTN(350, 560, 300, 50),
                           "Back to Main Menu"))
            {
                resetToMainMenu(g);
            }
        }

        return;
    }

    /* =========================================================
       STAGE 2: WHY ADRIAN COMMITTED THE CRIME
       GOOD ENDING ONLY
       ========================================================= */

    if (g->endStage == 2)
    {
        drawEndingBackground(g->goodEndingBackground);

        drawHeader("CASE SOLUTION");

        DrawText("THE MOTIVE", 60, 100, 22, GOLD);

        int y = drawTextWrapped(
            "Dr. Adrian Cross had been involved in falsifying "
            "ownership records connected to Alexander Whitmore's "
            "historical collection. His work as an archivist and "
            "restorer gave him access to valuable documents.",
            60, 140, 880, 20, RAYWHITE
        );

        y = drawTextWrapped(
            "Alexander discovered discrepancies in the records "
            "and intended to expose the truth before midnight. "
            "The recovered wax cylinder confirms that Alexander "
            "knew about the falsified ownership documents.",
            60, y + 15, 880, 20, RAYWHITE
        );

        y = drawTextWrapped(
            "The torn notebook page, written in Adrian's handwriting, "
            "shows his connection to the missing records and "
            "Alexander's discovery. Together, these clues establish "
            "the motive behind the crime.",
            60, y + 15, 880, 20, RAYWHITE
        );

        DrawText("THE CRIME", 60, y + 30, 22, GOLD);

        drawTextWrapped(
            "Adrian had a reason to prevent Alexander from exposing "
            "the falsified records. He was responsible for "
            "Alexander's death and attempted to maintain the "
            "appearance that he had remained occupied in the "
            "archive wing.",
            60, y + 65, 880, 20, RAYWHITE
        );

        if (drawButton(BTN(350, 560, 300, 50), "Next"))
        {
            g->endStage = 3;
        }

        return;
    }

    /* =========================================================
       STAGE 3: HOW THE EVIDENCE EXPOSED ADRIAN
       GOOD ENDING ONLY
       ========================================================= */

    if (g->endStage == 3)
    {
        drawEndingBackground(g->goodEndingBackground);

        drawHeader("THE FINAL VERDICT");

        DrawText("THE EVIDENCE CONNECTIONS", 60, 100, 22, GOLD);

        int y = drawTextWrapped(
            "The fabric fiber found on Alexander's desk was "
            "consistent with Adrian's archival work coat. "
            "Restoration wax on the fiber was also consistent "
            "with materials used in his workshop. These findings "
            "connected his work to the study.",
            60, 140, 880, 19, RAYWHITE
        );

        y = drawTextWrapped(
            "The wax cylinder revealed Alexander's concern about "
            "falsified ownership records. The notebook page "
            "connected Adrian's handwriting to the missing "
            "historical records.",
            60, y + 12, 880, 19, RAYWHITE
        );

        y = drawTextWrapped(
            "Thomas's security records placed Adrian in the "
            "archive wing during the relevant period, but could "
            "not establish his exact movements. Adrian himself "
            "admitted that he might have stepped out briefly. "
            "His alibi therefore could not account for every moment.",
            60, y + 12, 880, 19, RAYWHITE
        );

        y = drawTextWrapped(
            "The other clues provided alternative explanations "
            "for the other suspects' suspicious behavior. "
            "Eleanor's dispute concerned the will, Richard's "
            "argument concerned business records, Victoria knew "
            "about the recordings, and Thomas was responsible "
            "for the security irregularity.",
            60, y + 12, 880, 19, RAYWHITE
        );

        DrawText(
            "DR. ADRIAN CROSS WAS RESPONSIBLE.",
            60, y + 25, 22, GOLD
        );

        DrawText(
            "CASE STATUS: SOLVED",
            60, y + 60, 20, GREEN
        );

        if (drawButton(BTN(350, 560, 300, 50),
                       "Back to Main Menu"))
        {
            resetToMainMenu(g);
        }

        return;
    }
}



void saveGame(GameState *g)
{
    FILE *file = fopen("savegame.dat", "wb");

    if (file == NULL)
    {
        printf("Error: Could not open save file.\n");
        return;
    }

    SaveData data = {0};

    // Save clue progress
    for (int i = 0; i < TOTAL_CLUES; i++)
    {
        data.clueCollected[i] = g->clues[i].collected;
        data.clueAnalyzed[i] = g->clues[i].analyzed;
    }

    // Save suspect progress
    for (int i = 0; i < TOTAL_SUSPECTS; i++)
    {
        data.suspectQuestioned[i] = g->suspects[i].questioned;

        for (int j = 0; j < QUESTIONS_PER; j++)
        {
            data.questionAsked[i][j] = g->suspects[i].asked[j];
        }
    }

    // Save navigation and player information
    data.currentScreen = (int)g->screen;
    data.accused = g->accused;

    data.selected = g->selected;
    data.selectedQ = g->selectedQ;
    data.labSel = g->labSel;
    data.nbTab = g->nbTab;
    data.nbSel = g->nbSel;
    data.endStage = g->endStage;
    data.newClue = g->newClue;

    snprintf(data.detective_name,
             sizeof(data.detective_name),
             "%s", g->detective_name);

    data.name_length = g->name_length;

    // Write save data
    size_t written = fwrite(&data, sizeof(SaveData), 1, file);

    fclose(file);

    if (written == 1)
        printf("Game saved successfully!\n");
    else
        printf("Error: Could not write save file.\n");
}


int loadGame(GameState *g)
{
    FILE *file = fopen("savegame.dat", "rb");

    if (file == NULL)
    {
        printf("No saved game found.\n");
        return 0;
    }

    SaveData data;

    size_t read = fread(&data, sizeof(SaveData), 1, file);

    fclose(file);

    if (read != 1)
    {
        printf("Error: Invalid save file.\n");
        return 0;
    }

    // Validate general information
    if (data.currentScreen < SCREEN_MENU ||
        data.currentScreen > SCREEN_ENDING ||
        data.accused < -1 ||
        data.accused >= TOTAL_SUSPECTS ||
        data.selected < -1 ||
        data.selected >= TOTAL_SUSPECTS ||
        data.selectedQ < -1 ||
        data.selectedQ >= QUESTIONS_PER ||
        data.labSel < -1 ||
        data.labSel >= TOTAL_CLUES ||
        data.nbTab < 0 || data.nbTab > 1 ||
        data.nbSel < 0 || data.nbSel >= TOTAL_CLUES ||
        data.endStage < 0 || data.endStage > 3 ||
        data.name_length < 0 || data.name_length >= 50 ||
        memchr(data.detective_name, '\0',
               sizeof(data.detective_name)) == NULL ||
        strlen(data.detective_name) != (size_t)data.name_length)
    {
        printf("Error: Invalid save data.\n");
        return 0;
    }

    // Validate progress before modifying GameState
    for (int i = 0; i < TOTAL_CLUES; i++)
    {
        if (data.clueCollected[i] > 1 ||
            data.clueAnalyzed[i] > 1 ||
            (data.clueAnalyzed[i] && !data.clueCollected[i]))
        {
            printf("Error: Invalid clue data.\n");
            return 0;
        }
    }

    for (int i = 0; i < TOTAL_SUSPECTS; i++)
    {
        int questionCount = 0;

        for (int j = 0; j < QUESTIONS_PER; j++)
        {
            if (data.questionAsked[i][j] > 1)
            {
                printf("Error: Invalid question data.\n");
                return 0;
            }

            questionCount += data.questionAsked[i][j];
        }

        if (data.suspectQuestioned[i] != questionCount)
        {
            printf("Error: Invalid suspect progress.\n");
            return 0;
        }
    }

    // Initialize story information first
    loadCaseData(g);

    // Restore clue progress
    for (int i = 0; i < TOTAL_CLUES; i++)
    {
        g->clues[i].collected = data.clueCollected[i];
        g->clues[i].analyzed = data.clueAnalyzed[i];
    }

    // Restore suspect progress
    for (int i = 0; i < TOTAL_SUSPECTS; i++)
    {
        g->suspects[i].questioned = data.suspectQuestioned[i];

        for (int j = 0; j < QUESTIONS_PER; j++)
        {
            g->suspects[i].asked[j] = data.questionAsked[i][j];
        }
    }

    // Restore player information
    memcpy(g->detective_name,
           data.detective_name,
           sizeof(g->detective_name));

    g->name_length = data.name_length;

    // Restore game navigation
    g->screen = (GameScreen)data.currentScreen;
    g->accused = data.accused;

    g->selected = data.selected;
    g->selectedQ = data.selectedQ;
    g->labSel = data.labSel;
    g->nbTab = data.nbTab;
    g->nbSel = data.nbSel;
    g->endStage = data.endStage;
    g->newClue = data.newClue;

    printf("Game loaded successfully!\n");

    return 1;
}



/* -------------------------------------------------------------- dispatcher */

void updateAndDraw(GameState *g)
{
    switch (g->screen) {
        case SCREEN_MENU:         screenMenu(g);         break;
        case SCREEN_NAME_INPUT:  handle_name_input(g);  screenNameInput(g);   break;
        case SCREEN_INSTRUCTIONS: screenInstructions(g); break;
        case SCREEN_CASE_SELECT:  screenCaseSelect(g);   break;
        case SCREEN_BRIEFING:     screenBriefing(g);     break;
        case SCREEN_CASE_MENU:    screenCaseMenu(g);     break;
        case SCREEN_CRIME_SCENE:  screenCrimeScene(g);   break;
        case SCREEN_EVIDENCE:     screenEvidence(g);     break;
        case SCREEN_SUSPECTS:     screenSuspects(g);     break;
        case SCREEN_INTERVIEW:    screenInterview(g);    break;
        case SCREEN_LAB:          screenLab(g);          break;
        case SCREEN_NOTEBOOK:     screenNotebook(g);     break;
        case SCREEN_ACCUSE:       screenAccuse(g);       break;
        case SCREEN_ENDING:       screenEnding(g);       break;
    }
}

