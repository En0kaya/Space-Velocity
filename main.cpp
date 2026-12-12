#include "raylib.h"
#include "scene.h"
#include "menu.h"
#include "game.h"
#include "inventory.h"
#include "mapselector.h"
#include "save_system.h"

int main() {
    SetConfigFlags(FLAG_VSYNC_HINT);
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_BORDERLESS_WINDOWED_MODE);
    InitWindow(0, 0, "Space Velocity");
    LoadGameAssets();
    SetTargetFPS(120);

    Scene currentScene = MENU;
    InitMenu();
    InitGame();
    InitInv();
    InitMapSelector();
    SetupGame();


    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        switch (currentScene) {
            case MENU:
                UpdateAndDrawMenu(currentScene);
                break;

            case GAME:
                UpdateAndDrawGame(currentScene, dt);
                break;
                
            case INVENTORY:
                UpdateAndDrawInv(currentScene);
                break;
            
            case MAPSELECTOR:
                UpdateAndDrawMapSelector(currentScene);
                break;
        }
        if (IsKeyDown(KEY_F11)) ToggleBorderlessWindowed();
    }
    UnloadGameAssets();
    CloseWindow();
    return 0;
}
