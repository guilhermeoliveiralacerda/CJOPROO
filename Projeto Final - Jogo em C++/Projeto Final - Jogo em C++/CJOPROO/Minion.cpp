#include "Minion.h"

Minion::Minion(Vector2 startPos, Vector2 s, int hp, float speed)
    : Enemy(startPos, s, RED, hp),
      animState(MinionAnimState::IDLE),
      moveSpeed(speed),
      facingRight(false),
      isInvulnerable(false),
      invulnerableTimer(0.0f),
      stateTimer(0.0f),
      texIdle({ 0 }),
      texWalk({ 0 }),
      texHurt({ 0 }) {}

Minion::~Minion() {
    if (texIdle.id > 0) UnloadTexture(texIdle);
    if (texWalk.id > 0) UnloadTexture(texWalk);
    if (texHurt.id > 0) UnloadTexture(texHurt);
}

void Minion::TakeDamage(int amount) {
    if (!isActive || isInvulnerable) return;

    health -= amount;
    isInvulnerable = true;
    invulnerableTimer = 0.35f;
    animState = MinionAnimState::HURT;

    if (health <= 0) {
        health = 0;
        isActive = false;
    }
}

void Minion::Draw() {
    if (!isActive) return;

    Texture2D currentTex = texIdle;
    if (animState == MinionAnimState::HURT && texHurt.id > 0) {
        currentTex = texHurt;
    } else if (animState == MinionAnimState::WALK && texWalk.id > 0) {
        currentTex = texWalk;
    }

    if (currentTex.id > 0) {
        float srcW = (float)currentTex.width;
        float srcH = (float)currentTex.height;

        // Sprites originais olham para a DIREITA:
        // facingRight == true  -> srcW positivo (olhando para a direita)
        // facingRight == false -> -srcW negativo (espelhado olhando para a esquerda)
        Rectangle srcRec = { 0.0f, 0.0f, facingRight ? srcW : -srcW, srcH };
        Rectangle destRec = { position.x, position.y, size.x, size.y };

        Color tint = WHITE;
        if (isInvulnerable && ((int)(invulnerableTimer * 20.0f) % 2 == 0)) {
            tint = Fade(RED, 0.6f);
        }

        DrawTexturePro(currentTex, srcRec, destRec, { 0.0f, 0.0f }, 0.0f, tint);
    } else {
        DrawRectangleV(position, size, RED);
    }

    // Barra de vida
    DrawRectangle((int)position.x, (int)position.y - 12, (int)size.x, 5, RED);
    float hpRatio = (float)health / (float)maxHealth;
    DrawRectangle((int)position.x, (int)position.y - 12, (int)(size.x * hpRatio), 5, GREEN);
}