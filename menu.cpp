#include "menu.h"
#include "raylib.h"
#include "save_system.h"

static Camera3D camera = { 0 };

static Texture2D background = { 0 };

void InitMenu() {
    camera.position = { 0.0f, 0.0f, 6.0f };
    camera.target   = { 0.0f, 0.0f, 0.0f };
    camera.up       = { 0.0f, 1.0f, 0.0f };
    camera.fovy     = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    background = LoadTexture("assets/menu.png"); 
}

void UpdateAndDrawMenu(Scene& currentScene) {
    if (IsKeyPressed(KEY_ENTER)) {
        currentScene = MAPSELECTOR;
        bool success = false;
        SaveData loaded = LoadGame(saveFileName, &success);
        if (success) {
            currentSave = loaded;
        }
    }
    
    BeginDrawing();
        ClearBackground(RAYWHITE);
                if (background.id > 0) {
            DrawTexture(background, 0, 0, WHITE);
        }

        DrawText("Tutorial :\nSPACE or LEFT SHIFT : Acceleration\nZQSD : Movement\n\nthere is two type of obstacle :\nWALL : kill when touch (generally the same color than the ground)\nRING : semi transparent, offer a speed boost, in rare case they \ncan be a trap.\"\n\nAnd there is a stopwatch.", 1080, 160,20,BLACK);
        DrawText("Space Velocity", 100, 150, 50, BLACK);
        DrawText("Press ENTER to play", 100, 230, 25, DARKGRAY);
    EndDrawing();
}

