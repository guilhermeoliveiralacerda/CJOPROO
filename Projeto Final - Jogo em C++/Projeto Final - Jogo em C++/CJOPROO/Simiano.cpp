#include "Simiano.h"
#include <cmath>

Simiano::Simiano(Vector2 startPos)
    : Minion(startPos, { 95.0f, 105.0f }, 7, 75.0f) { // 7 HP equilibrado
    texIdle = LoadTexture("assets/simiano_idle.png");
    texWalk = LoadTexture("assets/simiano_walk.png");
    texHurt = LoadTexture("assets/simiano_hurt.png");

    SetTextureFilter(texIdle, TEXTURE_FILTER_POINT);
    SetTextureFilter(texWalk, TEXTURE_FILTER_POINT);
    SetTextureFilter(texHurt, TEXTURE_FILTER_POINT);
}

void Simiano::Update(float dt) {
    UpdateCombat(dt, { 0, 0 });
}

void Simiano::UpdateCombat(float dt, Vector2 playerPos) {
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

    stateTimer -= dt;

    // Se estiver longe, avança na direção do Lion-O
    if (dist > 45.0f) {
        float dir = facingRight ? 1.0f : -1.0f;
        position.x += dir * moveSpeed * dt;
        if (!isInvulnerable) animState = MinionAnimState::WALK;
    } else {
        // Perto do Lion-O: golpeia e mantém pressão
        if (!isInvulnerable) {
            animState = MinionAnimState::ATTACK;
        }
    }
}