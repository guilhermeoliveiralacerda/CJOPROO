#ifndef ENEMY_H
#define ENEMY_H

#include "Entity.h"

class Enemy : public Entity {
protected:
    int health;
    int maxHealth;
    bool isActive;
    bool isStunned;
    bool isUnderground;

public:
    Enemy(Vector2 startPos, Vector2 s, Color c, int hp)
        : Entity(startPos, s, c),
          health(hp),
          maxHealth(hp),
          isActive(true),
          isStunned(false),
          isUnderground(false) {}

    virtual ~Enemy() = default;

    virtual void TakeDamage(int amount) {
        if (!isActive) return;
        health -= amount;
        if (health <= 0) {
            health = 0;
            isActive = false;
        }
    }

    void SetPosition(Vector2 pos) { position = pos; }
    void SetActive(bool active) { isActive = active; }

    void ResetEnemy(Vector2 newPos, int hp) {
        position = newPos;
        health = hp;
        maxHealth = hp;
        isActive = true;
        isStunned = false;
        isUnderground = false;
    }

    int GetHealth() const { return health; }
    int GetMaxHealth() const { return maxHealth; }
    bool IsActive() const { return isActive; }
    bool IsStunned() const { return isStunned; }
    bool IsUnderground() const { return isUnderground; }
};

#endif