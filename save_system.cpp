#include "save_system.h"
#include <cstring>
#include <cstdlib>

SaveData currentSave = { 100.0f, 50.0f, 20.0f, "maps/level1.txt"};
const char *saveFileName = "savegame.dat";

bool SaveGame(const char *fileName, SaveData data) {
    return SaveFileData(fileName, &data, sizeof(SaveData));
}

// Reads the binary file and returns the SaveData struct
SaveData LoadGame(const char *fileName, bool *success) {
    SaveData loadedData = { 0 };
    if (success != nullptr) *success = false;

    if (FileExists(fileName)) {
        int dataSize = 0;
        unsigned char *fileData = LoadFileData(fileName, &dataSize);

        if (fileData != nullptr && dataSize == sizeof(SaveData)) {
            loadedData = *(SaveData *)fileData;
            if (success != nullptr) *success = true;
        }

        UnloadFileData(fileData);
    }

    return loadedData;
}
bool ReadSave() {
    bool ok = false;
    SaveData loaded = LoadGame(saveFileName, &ok);
    if (ok) currentSave = loaded;
    return ok;
}

void WriteSave() {
    SaveGame(saveFileName, currentSave);
}

int GetMapIndex(const char *path) {
    const char *p = strstr(path, "level");
    if (!p) return -1;
    int n = atoi(p + 5);
    return (n >= 1 && n <= MAP_COUNT) ? n - 1 : -1;
}