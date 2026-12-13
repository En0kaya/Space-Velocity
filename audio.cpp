#include "audio.h"
#include "raylib.h"

static Music musicMenu, musicGame;
static Music* currentMusic = nullptr;

static void PlayMusic(Music* m) {
    if (currentMusic == m) return;
    if (currentMusic) StopMusicStream(*currentMusic);
    currentMusic = m;
    if (m) PlayMusicStream(*m);
}

void LoadAudio() {
    musicGame = LoadMusicStream("assets/musics/Hop swing cut.wav");
    musicMenu = LoadMusicStream("assets/musics/Racing in space.wav");
    musicMenu.looping = true;
    musicGame.looping = true;
}

void UpdateAudio(Scene scene) {
    static Scene last = (Scene)-1;
    if (scene != last) { 
        last = scene;
        switch (scene) {
            case MENU:
            case MAPSELECTOR: PlayMusic(&musicMenu); break;
            case GAME:        PlayMusic(&musicGame); break;
            default: break;
        }
    }
    if (currentMusic) UpdateMusicStream(*currentMusic);
}

void UnloadAudio() {
    UnloadMusicStream(musicMenu);
    UnloadMusicStream(musicGame);
}