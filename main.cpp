#include "raylib.h"
#include "scene.h"
#include "menu.h"
#include "game.h"
#include "inventory.h"
#include "mapselector.h"
#include "save_system.h"
#include "audio.h"

int main() {
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_BORDERLESS_WINDOWED_MODE);
    InitWindow(0, 0, "Space Velocity");
    InitAudioDevice();
    LoadGameAssets();
    LoadAudio();
    Image icon = LoadImage("assets/textures/logo.png");
    ImageFormat(&icon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    SetWindowIcon(icon);
    UnloadImage(icon);
    SetTargetFPS(120);

    Scene currentScene = MENU;
    InitMenu();
    InitGame();
    InitInv();
    InitMapSelector();
    SetupGame();

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        UpdateAudio(currentScene);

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

        if (IsKeyPressed(KEY_F11)) ToggleBorderlessWindowed();
    }

    UnloadAudio();
    UnloadGameAssets();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}