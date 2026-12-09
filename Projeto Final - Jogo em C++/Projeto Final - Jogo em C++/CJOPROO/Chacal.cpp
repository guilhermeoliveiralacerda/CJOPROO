#include "Chacal.h"
#include <cmath>

Chacal::Chacal(Vector2 startPos)
    : Minion(startPos, { 85.0f, 95.0f }, 5, 105.0f), // 5 HP: rápido porém frágil
      dashTimer(0.0f) {
    texIdle = LoadTexture("assets/chacal_idle.png");
    texWalk = LoadTexture("assets/chacal_walk.png");
    texHurt = LoadTexture("assets/chacal_hurt.png");

    SetTextureFilter(texIdle, TEXTURE_FILTER_POINT);
    SetTextureFilter(texWalk, TEXTURE_FILTER_POINT);
    SetTextureFilter(texHurt, TEXTURE_FILTER_POINT);
}

void Chacal::Update(float dt) {
    UpdateCombat(dt, { 0, 0 });
}

void Chacal::UpdateCombat(float dt, Vector2 playerPos) {
    if (!isActive) return;

    if (isInvulnerable) {
        invulnerableTimer -= dt;
        if (invulnerableTimer <= 0.0f) {
            isInvulnerable = false;
            animState = MinionAnimState::IDLE;
        }
    }

    float myCenter = position.x + size.x * 0.5f;
    float playerCenter = playerPos.x + 30.0f;
    facingRight = (playerCenter > myCenter);
    float dist = fabsf(playerCenter - myCenter);

    dashTimer += dt;

    if (dist > 42.0f) {
        float dir = facingRight ? 1.0f : -1.0f;
        position.x += dir * moveSpeed * dt;
        if (!isInvulnerable) animState = MinionAnimState::WALK;
    } else {
        if (!isInvulnerable) animState = MinionAnimState::ATTACK;
    }
}