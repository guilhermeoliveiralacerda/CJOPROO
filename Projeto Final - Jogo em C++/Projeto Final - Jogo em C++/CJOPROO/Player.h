#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"

enum class WeaponState {
    UNARMED,
    CLAW_SHIELD,
    AWAKENED_SWORD
};

class Player : public Entity {
private:
    Vector2 velocity;
    float moveSpeed;
    float jumpForce;
    bool isGrounded;
    bool facingRight;

    WeaponState currentWeapon;
    int health;
    int maxHealth;

    bool isInvulnerable;
    float invulnerableTimer;
    const float invulnerableDuration = 0.8f;

    bool isAttacking;
    float attackTimer;
    Rectangle attackHitbox;

    bool isClawShooting;
    Vector2 clawPos;
    float clawDistance;
    const float clawMaxDistance = 260.0f;
    const float clawSpeed = 700.0f;
    bool clawRetracting;

    float clawCooldown;
    const float clawMaxCooldown = 8.0f;

    Texture2D texIdle;
    Texture2D texRun;
    Texture2D texJump;
    Texture2D texClaw;
    Texture2D texSlash;
    Texture2D texHurt;

public:
    Player(Vector2 startPos);
    ~Player() override;

    void Update(float dt) override;
    void Draw() override;
    void TakeDamage(int amount);

    void SetPosition(Vector2 pos) { position = pos; }

    // Destrava qualquer animação de soco/corrida na hora!
    void ForceIdle() {
        isAttacking = false;
        attackTimer = 0.0f;
        attackHitbox = { 0, 0, 0, 0 };
        velocity.x = 0.0f;
    }

    void SetWeaponState(WeaponState state) { currentWeapon = state; }
    WeaponState GetWeaponState() const { return currentWeapon; }

    bool CanUseClaw() const { return currentWeapon == WeaponState::CLAW_SHIELD && clawCooldown <= 0.0f; }
    bool IsClawShooting() const { return isClawShooting; }
    void RetractClaw() { clawRetracting = true; }

    Rectangle GetClawHitbox() const {
        return { clawPos.x - 8.0f, clawPos.y - 8.0f, 16.0f, 16.0f };
    }

    bool IsAttacking() const { return isAttacking; }
    Rectangle GetAttackHitbox() const { return attackHitbox; }

    int GetHealth() const { return health; }
    int GetMaxHealth() const { return maxHealth; }
    float GetClawCooldown() const { return clawCooldown; }
    bool IsFacingRight() const { return facingRight; }
    bool IsInvulnerable() const { return isInvulnerable; }
};

#endif