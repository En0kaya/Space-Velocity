#pragma once
#include "scene.h"

void InitGame();
void SetupGame();
void UpdateAndDrawGame(Scene& currentScene, float dt);
void LoadGameAssets();
void UnloadGameAssets();
