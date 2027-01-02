#ifndef ASSETS_H
#define ASSETS_H

#include "globals.h"

static Texture2D menuBgTexture;
static Texture2D saturnTexture;
static Texture2D earthTexture;
static Texture2D astronautTexture;
static Texture2D dancerTexture;
static Texture2D guitarTexture;
static Texture2D ufoTexture;
static Texture2D key5Texture;

inline void loadFonts()
{
    defaultFont = LoadFontEx("data/fonts/ARCADE_N.TTF", 256, nullptr, 0);
}

inline void unloadFonts()
{
    UnloadFont(defaultFont);
}

inline void loadImages()
{
    key1Texture = LoadTexture("data/textures/note1_blue.png");
    key2Texture = LoadTexture("data/textures/note2_purple.png");
    key3Texture = LoadTexture("data/textures/note3_teal.png");
    key4Texture = LoadTexture("data/textures/note4_orange.png");
    key5Texture = LoadTexture("data/textures/note5_yellow.png");
    logotypeTexture = LoadTexture("data/textures/logotype.png");
    menuBgTexture = LoadTexture("data/textures/menu_bg.png");
    saturnTexture = LoadTexture("data/textures/saturn.png");
    earthTexture = LoadTexture("data/textures/earth.png");
    astronautTexture = LoadTexture("data/textures/astronaut.png");
    dancerTexture = LoadTexture("data/textures/dancer.png");
    guitarTexture = LoadTexture("data/textures/guitar.png");
    ufoTexture = LoadTexture("data/textures/ufo.png");
}

inline void unloadImages()
{
    UnloadTexture(key1Texture);
    UnloadTexture(key2Texture);
    UnloadTexture(key3Texture);
    UnloadTexture(key4Texture);
    UnloadTexture(logotypeTexture);

}

inline void drawTexture(const Texture2D& texture, const Vector2 pos, const float size)
{
    drawTexture(texture, pos, { size, size });
}

inline void drawTexture(const Texture2D& texture, const Vector2 pos, const Vector2 size)
{
    const Rectangle source = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };
    const Rectangle destination = { pos.x, pos.y, size.x, size.y };
    DrawTexturePro(texture, source, destination, { 0.0f, 0.0f }, 0.0f, WHITE);
}

inline void loadSounds()
{
    key1Sound = LoadSound("data/sounds/alien.mp3");
    key2Sound = LoadSound("data/sounds/alien.mp3");
    key3Sound = LoadSound("data/sounds/alien.mp3");
    key4Sound = LoadSound("data/sounds/alien.mp3");
    SetSoundPitch(key1Sound, 1.0f);
    SetSoundPitch(key2Sound, 1.2f);
    SetSoundPitch(key3Sound, 1.5f);
    SetSoundPitch(key4Sound, 1.8f);
}

inline void unloadSounds()
{
    UnloadSound(key1Sound);
    UnloadSound(key2Sound);
    UnloadSound(key3Sound);
    UnloadSound(key4Sound);
    UnloadSound(keyMissSound);
}

inline void play(const Sound& sound)
{
    PlaySound(sound);
}

inline void stop(const Sound& sound)
{
    StopSound(sound);
}

#endif // ASSETS_H
