#include "mapselector.h"
#include "raylib.h"
#include "save_system.h"
#include <iostream>
#include <cstring>
#include "game.h"

static Camera3D camera = { 0 };


void button(Vector2 pos, Vector2 size, Color color, const char *text, const char *level, const char *description) {
    DrawRectangleV(pos, size, color);
    DrawText(text, pos.x, pos.y,35,BLACK);


    if (CheckCollisionPointRec(GetMousePosition(), Rectangle { pos.x, pos.y, size.x, size.y })) {
        DrawText(description, 1080, 160,25,BLACK);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            strncpy(currentSave.CurrentMap, level, sizeof(currentSave.CurrentMap) - 1);
            currentSave.CurrentMap[sizeof(currentSave.CurrentMap) - 1] = '\0';
            WriteSave();
        }
    }
}

void InitMapSelector() {
    camera.position = { 0.0f, 0.0f, 6.0f };
    camera.target   = { 0.0f, 0.0f, 0.0f };
    camera.up       = { 0.0f, 1.0f, 0.0f };
    camera.fovy     = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

void UpdateAndDrawMapSelector(Scene& currentScene) {
    if (IsKeyPressed(KEY_ENTER)) {
        InitGame();
        currentScene = GAME;
    }
    
    BeginDrawing();
        ClearBackground(RAYWHITE);
        
        DrawText("Choose a map", 100, 150, 50, BLACK);
        DrawText("Put custom map directories under", 100, 230, 25, DARKGRAY);
        
        button(Vector2 {110.0f,790.0f}, Vector2 {120.0f,50.0f}, GRAY, "level1", "maps/level1.txt","The first level :\n\ndifficulty : 1/10\nDescription : a simple race made to discover RIFT and wall");
        button(Vector2 {250.0f,790.0f}, Vector2 {120.0f,50.0f}, GRAY, "level2", "maps/level2.txt","");
        button(Vector2 {390.0f,790.0f}, Vector2 {120.0f,50.0f}, GRAY, "level3", "maps/level3.txt","");
        button(Vector2 {530.0f,790.0f}, Vector2 {120.0f,50.0f}, GRAY, "level4", "maps/level4.txt","");
        button(Vector2 {670.0f,790.0f}, Vector2 {120.0f,50.0f}, GRAY, "level5", "maps/level5.txt","");
        button(Vector2 {810.0f,790.0f}, Vector2 {120.0f,50.0f}, GRAY, "level3", "maps/level6.txt","");
        
        DrawText(TextFormat("x : %.2i", GetMouseX()), 10, 30, 20, BLACK);
        DrawText(TextFormat("y : %.2i", GetMouseY()), 10, 60, 20, BLACK);
    EndDrawing();
}
