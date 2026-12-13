#include "mapselector.h"
#include "raylib.h"
#include "save_system.h"
#include <iostream>
#include <cstring>
#include "game.h"
#include <cmath>

static Camera3D camera = { 0 };


void button(Vector2 pos, Vector2 size, Color color, const char *text, const char *level, const char *description) {
    DrawRectangleV(pos, size, color);
    DrawText(text, pos.x, pos.y,35,BLACK);
    
    int idx = GetMapIndex(level);
    float t = (idx >= 0) ? currentSave.bestTimes[idx] : 0.0f;
    if (t > 0.0f)
        DrawText(TextFormat("%02d:%05.2f", (int)t / 60, fmodf(t, 60.0f)), pos.x, pos.y + 55, 20, DARKGRAY);
    else
        DrawText("--:--.--", pos.x, pos.y + 55, 20, DARKGRAY);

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
        DrawText("Press ENTER to play", 100, 230, 25, DARKGRAY);
        
        button(Vector2 {110.0f,790.0f}, Vector2 {120.0f,50.0f}, GRAY, "level1", "maps/level1.txt", "Level 1 :\nBase difficulty : 1/10\nA simple level made to discover wall\n\nSpeedrun difficulty : 4/10");
        button(Vector2 {250.0f,790.0f}, Vector2 {120.0f,50.0f}, GRAY, "level2", "maps/level2.txt", "Level 2 :\nBase difficulty : 2/10\nA simple level made to discover ring\n\nSpeedrun difficulty : 5/10");
        button(Vector2 {390.0f,790.0f}, Vector2 {120.0f,50.0f}, GRAY, "level3", "maps/level3.txt", "Level 3 :\nBase difficulty : 4/10\nA medium level made to train tight movement\n\nSpeedrun difficulty : 7/10");
        button(Vector2 {530.0f,790.0f}, Vector2 {120.0f,50.0f}, GRAY, "level4", "maps/level4.txt", "Level 4 :\nBase difficulty : 6/10\nA medium level made to train very tight movement\n\nSpeedrun difficulty : 9/10");
        button(Vector2 {670.0f,790.0f}, Vector2 {120.0f,50.0f}, GRAY, "level5", "maps/level5.txt", "Level 5 :\nBase difficulty : 8/10\nA hard level where the key is timing.\n\nSpeedrun difficulty : 10/10");
        button(Vector2 {810.0f,790.0f}, Vector2 {120.0f,50.0f}, GRAY, "level3", "maps/level6.txt", "Level 6 :\nBase difficulty : 10/10\nThe unnerfed level 5\n\nSpeedrun difficulty : 11/10");
        
        // DrawText(TextFormat("x : %.2i", GetMouseX()), 10, 30, 20, BLACK);
        // DrawText(TextFormat("y : %.2i", GetMouseY()), 10, 60, 20, BLACK);
    EndDrawing();
}
