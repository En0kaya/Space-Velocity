#ifndef SAVE_SYSTEM_H
#define SAVE_SYSTEM_H

#include "raylib.h"
#include <stdbool.h>

typedef struct {
    float maxSpeed;
    float minSpeed;
    float Acceleration;
    char CurrentMap[64];
} SaveData;

extern SaveData currentSave;
extern const char *saveFileName;

bool SaveGame(const char *fileName, SaveData data);
SaveData LoadGame(const char *fileName, bool *success);

void WriteSave();
bool ReadSave();

#endif
