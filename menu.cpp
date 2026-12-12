#include "menu.h"
#include "raylib.h"
#include "save_system.h"

static Camera3D camera = { 0 };

void InitMenu() {
    camera.position = { 0.0f, 0.0f, 6.0f };
    camera.target   = { 0.0f, 0.0f, 0.0f };
    camera.up       = { 0.0f, 1.0f, 0.0f };
    camera.fovy     = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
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
        
        BeginMode3D(camera);
            DrawCube({ 0.0f, -5.0f, -6.0 }, 1.5f, 1.5f, 20.0f, WHITE);
            DrawCubeWires({ 0.0f, -5.0f, -6.0 }, 1.5f, 1.5f, 20.0f, BLACK);
        EndMode3D();
        
        DrawText("Space Velocity", 100, 150, 50, BLACK);
        DrawText("Press ENTER to play", 100, 230, 25, DARKGRAY);
    EndDrawing();
}
