#include "game.h"
#include "raylib.h"
#include "raymath.h"
#include "save_system.h"
#include "map.h"
#define RLIGHTS_IMPLEMENTATION
#include "rlights.h"
#include <iostream>
#include <unordered_map>

static std::unordered_map<std::string, Model> modelCache;
void PrintMapObjects(const MapData& map) {
    std::cout << "Map: " << map.name << " | Objets (" << map.objects.size() << "):\n";

    for (size_t i = 0; i < map.objects.size(); ++i) {
        const auto& obj = map.objects[i];
        std::string typeName = (obj.type == RING) ? "RING" : "WALL";

        std::cout << "  [" << i << "] " << typeName
                  << " | x=" << obj.x
                  << " y=" << obj.y
                  << " z=" << obj.z
                  << " w=" << obj.w
                  << " d=" << obj.d
                  << " h=" << obj.h
                  << " model=" << obj.model
                  << " used=" << (obj.used ? "true" : "false")
                  << "\n";
    }
}

static Shader lightShader = { 0 };
static Light light = { 0 };

static MapData currentMap;

static float runTime = 0.0f;

static Camera3D camera = { 0 };
static Vector3 shipPos = { 0.0f, -1.25f, -5.0f };
static Vector2 velocity = { 0.0f, 0.0f };

static const float maxSpeed = 12.0f;
static const float friction = 0.80f;

static float lineOffset = 0.0f;

static Model ship = { 0 };
static Texture2D ship_texture = { 0 };

static float roadSpeed = 40.0f;
static float min_roadSpeed = 40.0f;
static float shipAcceleration = 10.0f;
static float max_roadSpeed = 80.0f;

static float MapZ = 0.0f;

static bool collison = false;

static bool spatial = false;
static float spatialTimer = 0.0f;
static const float spatialDuration = 2.0f;

static const float baseFOV = 45.0f;

bool AABB(Vector3 pos1, Vector3 pos2, float w1, float w2, float h1, float h2, float d1, float d2) {
    return (std::abs(pos1.x - pos2.x) <= (w1 + w2) * 0.5f) &&
           (std::abs(pos1.y - pos2.y) <= (h1 + h2) * 0.5f) &&
           (std::abs(pos1.z - pos2.z) <= (d1 + d2) * 0.5f);
}



void LoadGameAssets() {    
    ship = LoadModel("assets/models/ship.obj");
    ship_texture = LoadTexture("assets/textures/Gradient Pallete.png");

    lightShader = LoadShader("assets/shaders/lighting.vs", "assets/shaders/lighting.fs");
    lightShader.locs[SHADER_LOC_VECTOR_VIEW] = GetShaderLocation(lightShader, "viewPos");

    float ambient[4] = { 0.4f, 0.4f, 0.4f, 1.0f };
    SetShaderValue(lightShader, GetShaderLocation(lightShader, "ambient"), ambient, SHADER_UNIFORM_VEC4);

    if (ship.materialCount > 0) {
        ship.materials[0].maps[MATERIAL_MAP_ALBEDO].texture = ship_texture;
        ship.materials[0].shader = lightShader;
    }

    light = CreateLight(LIGHT_DIRECTIONAL, { 0.0f, 1.5f, 6.0f }, Vector3Zero(), WHITE, lightShader);
}

void UnloadGameAssets() {
    for (auto& [name, m] : modelCache) UnloadModel(m);
    modelCache.clear();
    UnloadModel(ship);
    UnloadTexture(ship_texture);
    UnloadShader(lightShader);
}

void InitGame() {
    camera.position = { 0.0f, 1.5f, 6.0f }; 
    camera.target   = { 0.0f, 0.0f, -10.0f };
    camera.up       = { 0.0f, 1.0f, 0.0f };
    camera.fovy     = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    
    shipPos  = { 0.0f, -1.25f, -5.0f }; 
    velocity = { 0.0f, 0.0f };
    
    if (!LoadMap(currentSave.CurrentMap, currentMap)) {
        TraceLog(LOG_WARNING, "map introuvable");
    } else {
        PrintMapObjects(currentMap);
    }
    
    for (auto& o : currentMap.objects) {
        if (o.type == MODEL && !modelCache.count(o.model)) {
            Model m = LoadModel(("assets/models/" + o.model + ".obj").c_str());
            Texture2D t = LoadTexture("assets/textures/Gradiant Palette.png");
            if (m.materialCount > 0) {
                m.materials[0].maps[MATERIAL_MAP_ALBEDO].texture = t;
                m.materials[0].shader = lightShader;
            }
            modelCache[o.model] = m;
        }
    }
    
    MapZ = 0.0f;
    
    collison = false;
    
    spatial = false;
    spatialTimer = 0.0f;
    
    runTime = 0.0f;
    
    for (auto& o : currentMap.objects) o.used = false;
}

void SetupGame() {
    ReadSave();
    max_roadSpeed = currentSave.maxSpeed;
    min_roadSpeed = currentSave.minSpeed;
    shipAcceleration = currentSave.Acceleration;
}


void wall(const MapData& map) {
    for (size_t i = map.objects.size(); i > 0; --i) {
        const auto& obj = map.objects[i-1];
        float relZ = obj.z - MapZ;
        if (obj.type == WALL) {
            if (relZ > -20.0f && relZ < 750.0f) {
                Vector3 wall_pos = { obj.x, obj.y, -relZ };
                
                DrawCube(wall_pos, obj.w, obj.h, obj.d, currentMap.environment1);
                DrawCubeWires(wall_pos, obj.w, obj.h, obj.d, currentMap.lines);
                
                if (AABB(wall_pos, shipPos, obj.w, 1.75f, obj.h, 1.5f, obj.d, 2.0f)) {
                    TraceLog(LOG_INFO, "COLLISION !");
                    collison = true;
                }
            }
        }
        if (obj.type == RING) {
            if (relZ > -20.0f && relZ < 750.0f) {
                Vector3 wall_pos = { obj.x, obj.y, -relZ };
                
                DrawCube(wall_pos, obj.w, obj.h, obj.d, currentMap.ring);
                DrawCubeWires(wall_pos, obj.w, obj.h, obj.d, currentMap.lines);
                
                if (AABB(wall_pos, shipPos, obj.w, 1.75f, obj.h, 1.5f, obj.d, 2.0f)) {
                    spatial = true;
                    spatialTimer = spatialDuration;
                }
            }
        }
        if (obj.type == MODEL) {
            if (relZ > -20.0f && relZ < 750.0f) {
                Vector3 pos = { obj.x, obj.y, -relZ };
                DrawModelEx(modelCache[obj.model], pos, {0,1,0}, 180.0f, {obj.w, obj.w, obj.w}, WHITE);
            }
        }
    }
}


void UpdateAndDrawGame(Scene& currentScene, float dt) {
    
    runTime += dt;

    if (MapZ > currentMap.length) {
        int idx = GetMapIndex(currentSave.CurrentMap);
        if (idx >= 0 && (currentSave.bestTimes[idx] == 0.0f || runTime < currentSave.bestTimes[idx])) {
            currentSave.bestTimes[idx] = runTime;
            WriteSave();
        }
        currentScene = MAPSELECTOR;
    }
    
    if (MapZ > currentMap.length) currentScene=MAPSELECTOR;
    
    // 1. Movement
    Vector2 input = { 0.0f, 0.0f };
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) input.x += 1.0f;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  input.x -= 1.0f;
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    input.y += 1.0f;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  input.y -= 1.0f;
    
    if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_SPACE)) {
        roadSpeed += shipAcceleration * dt; 
    } else {
        roadSpeed = Lerp(roadSpeed, min_roadSpeed, 1.75f * dt); 
    }
    
    if (spatial) {
        spatialTimer -= dt;
        if (spatialTimer <= 0.0f) {
            spatial = false;
            spatialTimer = 0.0f;
        }
    }
    
    if (spatial == true){
        roadSpeed = Clamp(roadSpeed, min_roadSpeed*2, max_roadSpeed*4);
    } else {
        roadSpeed = Clamp(roadSpeed, min_roadSpeed, max_roadSpeed);
    }
    
    if (Vector2Length(input) > 0.0f) {
        input = Vector2Normalize(input);
        velocity.x = Lerp(velocity.x, input.x * maxSpeed, 12.0f * dt);
        velocity.y = Lerp(velocity.y, input.y * maxSpeed, 12.0f * dt);
    } else {
        velocity.x *= friction;
        velocity.y *= friction;
    }
    
    shipPos.x += velocity.x * dt;
    shipPos.y += velocity.y * dt;

    // 2. Soft borders 
    if (shipPos.x > 6.7f || shipPos.x < -6.7f) {
        shipPos.x = Clamp(shipPos.x, -6.7f, 6.7f);  
        velocity.x *= 0.2f;
    }
    if (shipPos.y > 3.75f || shipPos.y < -1.0f) {
        shipPos.y = Clamp(shipPos.y, -1.0f, 3.75f);
        velocity.y *= 0.2f;
    }

    // 3. Camera follow
    camera.position.x = Lerp(camera.position.x, -(shipPos.x / 13.0f), 13.0f * dt);
    camera.position.y = Lerp(camera.position.y, 1.5f - (shipPos.y / 13.0f), 13.0f * dt);

    if (IsKeyPressed(KEY_M)) {
        InitGame();
        currentScene = MENU;
    }

    lineOffset += roadSpeed * dt;
    if (lineOffset >= 10.0f) {
        lineOffset -= 10.0f;
    }
    
    float targetFOV = Clamp(baseFOV + (roadSpeed - 40.0f) * 0.5f, 45.0f, 85.0f);
    camera.fovy = Lerp(camera.fovy, targetFOV, 8.0f * dt);
    
    MapZ += roadSpeed * dt;
    
    SetShaderValue(lightShader, lightShader.locs[SHADER_LOC_VECTOR_VIEW], &camera.position, SHADER_UNIFORM_VEC3);
    UpdateLightValues(lightShader, light);
    
    // 4. Render 
    BeginDrawing();
        ClearBackground(currentMap.sky);

        BeginMode3D(camera);
            DrawPlane({ 0.0f, -2.0f, -200.0f }, { 30.0f, 500.0f }, currentMap.ground);

            DrawLine3D({ -7.5f, -1.99f, 10.0f }, { -7.5f, -1.99f, -450.0f }, currentMap.lines);
            DrawLine3D({  7.5f, -1.99f, 10.0f }, {  7.5f, -1.99f, -450.0f }, currentMap.lines);

            for (float z = -300.0f; z <= 10.0f; z += 10.0f) {
                float currentZ = z + lineOffset;
                DrawLine3D({ -7.5f, -1.99f, currentZ }, { 7.5f, -1.99f, currentZ }, currentMap.lines);
            }
            
            DrawCubeV({ 0.0f, -1.99f, -(currentMap.length - MapZ) }, { 15.0f, 10.0f, 10.0f }, currentMap.sky);
            
            DrawModelEx(ship, shipPos, { 0.0f, 1.0f, 0.0f }, 180.0f, { 1.0f, 1.0f, 1.0f }, WHITE);
            wall(currentMap);
            // DrawCube(shipPos, 1.75f, 1.5f, 2.0f, WHITE);
            // DrawCubeWires(shipPos, 1.75f, 1.5f, 2.0f, BLACK);
        EndMode3D();
        
        if (spatial == false) {
            // Draw speed counter
            float currentMinSpeed = spatial ? (min_roadSpeed * 2.0f) : min_roadSpeed;
            float currentMaxSpeed = spatial ? (max_roadSpeed * 4.0f) : max_roadSpeed;

            float range = currentMaxSpeed - currentMinSpeed;
            float progress = (range > 0.0f) ? (roadSpeed - currentMinSpeed) / range : 0.0f;
            progress = Clamp(progress, 0.0f, 1.0f);

            DrawRectangle(760, 40, 400, 40, { 70, 70, 70, 255 });
            DrawRectangle(760, 40, (int)(progress * 400.0f), 40, { 110, 110, 110, 255 });
            DrawText(TextFormat("Speed : %.2i", (int)(progress*10)), 760, 80, 20, BLACK);
        } else {
            DrawRectangle(760, 40, 400, 40, { 70, 70, 200, 255 });
            DrawText(TextFormat("Speed : %.2i", (int)(11)), 760, 80, 20, BLACK);
        }
        DrawText(TextFormat("MapZ : %.2f", MapZ), 10, 30, 20, BLACK);
        DrawText(TextFormat("Placeholder Models", MapZ), 850, 10, 20, BLACK);
        DrawText(TextFormat("%02d:%05.2f", (int)runTime / 60, fmodf(runTime, 60.0f)), 10, 60, 20, BLACK);
        
        DrawFPS(10, 10);
    EndDrawing();
    
    if (collison) InitGame();
    
}
