#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "globals.h"

inline void drawText(const Text& text)
{
    const Vector2 dimensions = MeasureTextEx(*text.font, text.str.c_str(), text.size * screenScale, text.spacing);

    const Vector2 pos = {
        (text.position.x * screenSize.x) - 0.5f * dimensions.x,
        (text.position.y * screenSize.y) - 0.5f * dimensions.y
    };

    DrawTextEx(*text.font, text.str.c_str(), pos, dimensions.y, text.spacing, text.color);
}

inline void InitGraphics()
{
    screenSize.x = static_cast<float>(GetScreenWidth());
    screenSize.y = static_cast<float>(GetScreenHeight());
    screenScale = std::min(screenSize.x, screenSize.y) / SCREEN_SCALE_DIVISOR;
    keySize = unscaledKeySize * screenScale;
}

inline void drawMenu()
{
    float size = std::min(screenSize.x, screenSize.y);
    Vector2 pos = {
        (screenSize.x - size) * 0.5f,
        (screenSize.y - size) * 0.5f
    };
    drawTexture(menuBgTexture, { 0.0f, 0.0f }, screenSize);
    float dancerWidth = screenSize.x * 0.16f;
    float dancerHeight = dancerWidth * dancerTexture.height / dancerTexture.width;
    drawTexture(dancerTexture, { screenSize.x * 0.78f, screenSize.y * 0.11f }, { dancerWidth, dancerHeight });
    float astronautWidth = screenSize.x * 0.17f;
    float astronautHeight = astronautWidth * astronautTexture.height / astronautTexture.width;
    drawTexture(astronautTexture, { screenSize.x * 0.08f, screenSize.y * 0.4f }, { astronautWidth, astronautHeight });
    float earthWidth = screenSize.x * 0.4f;
    float earthHeight = earthWidth * earthTexture.height / earthTexture.width;
    drawTexture(earthTexture, { screenSize.x * 0.62f, screenSize.y * 0.5f }, { earthWidth, earthHeight });
    float saturnWidth = screenSize.x * 0.25f;
    float saturnHeight = saturnWidth * saturnTexture.height / saturnTexture.width;
    drawTexture(saturnTexture, { screenSize.x * 0.02f, screenSize.y * 0.03f }, { saturnWidth, saturnHeight });
    float ufoWidth = screenSize.x * 0.4f;
    float ufoX = screenSize.x * 0.3f;
    float ufoTopHeight = ufoWidth * ufoTexture.height / ufoTexture.width * 0.7f;

    Rectangle topSource = { 0.0f, 0.0f, (float)ufoTexture.width, ufoTexture.height * 0.7f };
    Rectangle topDest = { ufoX, 0.0f, ufoWidth, ufoTopHeight };
    DrawTexturePro(ufoTexture, topSource, topDest, { 0.0f, 0.0f }, 0.0f, WHITE);

    Rectangle beamSource = { 0.0f, ufoTexture.height * 0.7f, (float)ufoTexture.width, ufoTexture.height * 0.3f };
    Rectangle beamDest = { ufoX, ufoTopHeight, ufoWidth, screenSize.y - ufoTopHeight };
    DrawTexturePro(ufoTexture, beamSource, beamDest, { 0.0f, 0.0f }, 0.0f, WHITE);
    float guitarWidth = screenSize.x * 0.6f;
    float guitarHeight = guitarWidth * guitarTexture.height / guitarTexture.width;
    float guitarAngle = 0.0f;
    Rectangle guitarSource = { 0.0f, 0.0f, (float)guitarTexture.width, (float)guitarTexture.height };
    Rectangle guitarDest = { screenSize.x * 0.58f, screenSize.y * 0.65f, guitarWidth, guitarHeight };
    DrawTexturePro(guitarTexture, guitarSource, guitarDest, { guitarWidth * 0.5f, guitarHeight * 0.5f }, guitarAngle, WHITE);
    if (static_cast<int>(GetTime() * 2) % 2 == 0) {
        drawText(menuText);
    }
}

inline void drawScore()
{
    Text scoreText = {
        "Score: " + std::to_string(score),
        WHITE,
        &defaultFont,
        32.0f,
        3.0f,
        { 0.2f, 0.9f }
    };
    drawText(scoreText);
    Text comboText = {
        "Combo: " + std::to_string(combo),
        WHITE,
        &defaultFont,
        32.0f,
        3.0f,
        { 0.8f, 0.9f }
    };
    drawText(comboText);

    Text livesText = {
        "Lives: " + std::to_string(lives),
        WHITE,
        &defaultFont,
        32.0f,
        3.0f,
        { 0.5f, 0.9f }
    };
    drawText(livesText);
}


inline void drawFretboard()
{
    const float xOffset = screenSize.x / 2.0f - 2.0f * keySize;
    const float yLimit = screenSize.y * bridgeOffset;

    // TODO

    for (int i = 0; i < 4; ++i) {
        const float stringX = xOffset + i * keySize + keySize * 0.5f;
        DrawLineEx({ stringX, 0 }, { stringX, yLimit }, stringWidth, WHITE);
    }

    DrawLineEx({ xOffset, yLimit }, { xOffset + 4.0f * keySize, yLimit }, stringWidth, WHITE);
}

inline void drawKeys()
{
    const float xOffset = screenSize.x / 2.0f - 2.0f * keySize;
    const float yLimit = screenSize.y * bridgeOffset;
    const float movementSpeed = keySize / static_cast<float>(reactionEpsilon * 2);
    const long long currentTime = dtmsSince(startTime);

    for (int i = trackSize - 1; i >= 0; i--) {
        const KeyboardKey type = track[i].type;

        const float x = xOffset + (type - KEY_ONE) * keySize;
        const float y = yLimit - (track[i].timestamp - currentTime) * movementSpeed;
        Texture2D texture = key1Texture;
switch (type) {
    case KEY_ONE:
    texture = key1Texture;
    break;
    case KEY_TWO:
    texture = key2Texture;
    break;
    case KEY_THREE:
    texture = key3Texture;
    break;
    case KEY_FOUR:
    texture = key4Texture;
    break;
default:
    break;}
        drawTexture(texture, { x, y }, keySize);
    }
}

inline void drawEndScreen()
{
    std::string title = "Results";
    if (lives <= 0) {
    title = "You Lose";
   }
   Text resultsText = {
        title,
        RED,
        &defaultFont,
        80.0f,
        3.0f,
        { 0.5f, 0.2f }
    };
    
    drawText(resultsText);
    
    Text scoreText = {
        "Score: " + std::to_string(score),
        WHITE,
        &defaultFont,
        40.0f,
        3.0f,
        { 0.5f, 0.4f }
    };
    drawText(scoreText);

        Text comboText = {
        "Max combo: " + std::to_string(maxCombo),
        WHITE,
        &defaultFont,
        40.0f,
        3.0f,
        { 0.5f, 0.5f }
    };
    drawText(comboText);

    drawText(endSubtitle);
}

#endif // GRAPHICS_H
