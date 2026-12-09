#ifndef ITEM_H
#define ITEM_H

#include "raylib.h"
#include <string>

enum class ItemType {
    CLAW_SHIELD,
    SWORD_OF_OMENS
};

class Item {
private:
    Vector2 position;
    Vector2 size;
    ItemType type;
    Texture2D texture;
    bool isCollected;
    float bobTimer;

public:
    Item(Vector2 pos, ItemType itemType, const std::string& texturePath);
    ~Item();

    void Update(float dt);
    void Draw();

    Rectangle GetBounds() const { return { position.x, position.y, size.x, size.y }; }
    bool IsCollected() const { return isCollected; }
    void Collect() { isCollected = true; }
    ItemType GetType() const { return type; }
};

#endif