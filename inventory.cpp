#include "inventory.h"
#include "raylib.h"
#include "save_system.h"

static Camera3D camera = { 0 };

void InitInv() {
    camera.position = { 0.0f, 0.0f, 6.0f };
    camera.target   = { 0.0f, 0.0f, 0.0f };
    camera.up       = { 0.0f, 1.0f, 0.0f };
    camera.fovy     = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

void UpdateAndDrawInv(Scene& currentScene) {
    if (IsKeyPressed(KEY_ENTER)) {
        currentScene = GAME;
    }
    
    BeginDrawing();
        ClearBackground(RAYWHITE);
        
        BeginMode3D(camera);
            DrawCube({ 0.0f, -5.0f, -6.0 }, 1.5f, 1.5f, 20.0f, WHITE);
            DrawCubeWires({ 0.0f, -5.0f, -6.0 }, 1.5f, 1.5f, 20.0f, BLACK);
        EndMode3D();
        
        DrawText("Space Velocity Inv", 100, 150, 50, BLACK);
        DrawText("Press ENTER dqd to play", 100, 230, 25, DARKGRAY);
    EndDrawing();
}
