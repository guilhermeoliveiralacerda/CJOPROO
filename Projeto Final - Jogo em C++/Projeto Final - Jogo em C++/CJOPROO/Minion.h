#ifndef MINION_H
#define MINION_H

#include "Enemy.h"

enum class MinionAnimState {
    IDLE,
    WALK,
    ATTACK,
    HURT
};

class Minion : public Enemy {
protected:
    MinionAnimState animState;
    float moveSpeed;
    bool facingRight;

    bool isInvulnerable;
    float invulnerableTimer;
    float stateTimer;

    Texture2D texIdle;
    Texture2D texWalk;
    Texture2D texHurt;

public:
    Minion(Vector2 startPos, Vector2 s, int hp, float speed);
    ~Minion() override;

    virtual void UpdateCombat(float dt, Vector2 playerPos) = 0;
    void TakeDamage(int amount) override;
    void Draw() override;

    // Faz o mutante entrar caminhando na tela olhando para o Lion-O!
    void WalkEntrance(float dt, float speed) {
        isActive = true;
        facingRight = false;
        animState = MinionAnimState::WALK;
        position.x -= speed * dt;
    }

    void StopAtIdle() {
        animState = MinionAnimState::IDLE;
        facingRight = false;
    }

    bool IsFacingRight() const { return facingRight; }
};

#endif