#pragma once
#include "raylib.h"
#include <string>
#include <vector>

enum ObjType { RING, WALL, MODEL };

struct MapObject {
    ObjType type;
    float z, x, y, w, h, d;
    std::string model;;
    bool used;
};

struct MapData {
    std::string name;
    float length = 0.0f;
    Color ground = { 247, 215, 169, 255 }; 
    Color lines  = { 220, 141, 22, 255 };
    Color sky  = { 220, 141, 22, 255 };
    Color environment1  = { 220, 141, 22, 255 };
    Color environment2  = { 220, 141, 22, 255 };
    Color ring  = { 220, 141, 50, 150 };
    std::vector<MapObject> objects;
};

bool LoadMap(const std::string& path, MapData& out);