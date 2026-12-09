#include "Item.h"
#include <cmath>

Item::Item(Vector2 pos, ItemType itemType, const std::string& texturePath)
    : position(pos), size({ 40.0f, 48.0f }), type(itemType), isCollected(false), bobTimer(0.0f) {
    texture = LoadTexture(texturePath.c_str());
    SetTextureFilter(texture, TEXTURE_FILTER_POINT);
}

Item::~Item() {
    UnloadTexture(texture);
}

void Item::Update(float dt) {
    if (isCollected) return;
    bobTimer += dt * 4.0f; // Efeito clássico de flutuar de leve
}

void Item::Draw() {
    if (isCollected) return;

    float offsetY = sinf(bobTimer) * 4.0f;
    float srcW = (float)texture.width;
    float srcH = (float)texture.height;

    Rectangle srcRec = { 0.0f, 0.0f, srcW, srcH };
    
    // Altura padronizada proporcional para os itens
    float displayH = 52.0f;
    float displayW = displayH * (srcW / srcH);

    Rectangle destRec = {
        position.x - (displayW - size.x) / 2.0f,
        position.y + offsetY - (displayH - size.y),
        displayW,
        displayH
    };

    // Aura suave de brilho no chão
    DrawCircleGradient((int)(position.x + size.x / 2.0f), (int)(position.y + size.y - 2.0f), 24, Fade(GOLD, 0.35f), Fade(BLANK, 0.0f));

    DrawTexturePro(texture, srcRec, destRec, { 0.0f, 0.0f }, 0.0f, WHITE);
}