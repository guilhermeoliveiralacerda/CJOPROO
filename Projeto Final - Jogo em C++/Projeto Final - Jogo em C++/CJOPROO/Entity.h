#ifndef ENTITY_H
#define ENTITY_H

#include "raylib.h"

// Classe base abstrata para todas as entidades do jogo
class Entity {
protected:
    Vector2 position;
    Vector2 size;
    Vector2 speed;
    Color debugColor;
    bool isActive;

public:
    Entity(Vector2 pos, Vector2 s, Color col)
        : position(pos), size(s), speed({0.0f, 0.0f}), debugColor(col), isActive(true) {}

    virtual ~Entity() = default;


    virtual void Update(float dt) = 0;
    virtual void Draw() = 0;

    
    Vector2 GetPosition() const { return position; }
    Vector2 GetSize() const { return size; }
    Rectangle GetBounds() const { return { position.x, position.y, size.x, size.y }; }
    bool IsActive() const { return isActive; }
    void SetActive(bool active) { isActive = active; }
};

#endif