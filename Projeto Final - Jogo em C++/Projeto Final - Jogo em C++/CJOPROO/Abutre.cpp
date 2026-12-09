#include "Abutre.h"
#include <cmath>

Abutre::Abutre(Vector2 startPos)
    : Minion(startPos, { 85.0f, 90.0f }, 4, 85.0f),
      shootCooldown(1.2f),
      isAiming(false) {
    texIdle = LoadTexture("assets/abutre_idle.png");
    texWalk = LoadTexture("assets/abutre_walk.png");
    texHurt = LoadTexture("assets/abutre_hurt.png");
    texAim  = LoadTexture("assets/abutre_aim.png");

    SetTextureFilter(texIdle, TEXTURE_FILTER_POINT);
    SetTextureFilter(texWalk, TEXTURE_FILTER_POINT);
    SetTextureFilter(texHurt, TEXTURE_FILTER_POINT);
    SetTextureFilter(texAim,  TEXTURE_FILTER_POINT);
}

Abutre::~Abutre() {
    if (texAim.id > 0) UnloadTexture(texAim);
}

void Abutre::ClearLaser(size_t index) {
    if (index < lasers.size()) {
        lasers.erase(lasers.begin() + index);
    }
}

void Abutre::Update(float dt) {
    UpdateCombat(dt, { 0, 0 });
}

void Abutre::UpdateCombat(float dt, Vector2 playerPos) {
    for (size_t i = 0; i < lasers.size();) {
        lasers[i].pos.x += lasers[i].speedX * dt;
        if (lasers[i].pos.x < 0.0f || lasers[i].pos.x > 2200.0f) {
            lasers.erase(lasers.begin() + i);
        } else {
            i++;
        }
    }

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

    shootCooldown -= dt;

    if (dist < 190.0f) {
        float dir = facingRight ? -1.0f : 1.0f;
        position.x += dir * (moveSpeed * 1.2f) * dt;
        isAiming = false;
        if (!isInvulnerable) animState = MinionAnimState::WALK;
    } else if (dist > 330.0f) {
        float dir = facingRight ? 1.0f : -1.0f;
        position.x += dir * moveSpeed * dt;
        isAiming = false;
        if (!isInvulnerable) animState = MinionAnimState::WALK;
    } else {
        isAiming = true;
        if (!isInvulnerable) animState = MinionAnimState::ATTACK;

        // Dispara rápido com tempo cortado pela metade
        if (shootCooldown <= 0.0f) {
            shootCooldown = 1.2f;
            LaserBeam lb;
            lb.pos = { facingRight ? (position.x + size.x) : position.x, position.y + 40.0f };
            lb.speedX = facingRight ? 480.0f : -480.0f;
            lb.active = true;
            lasers.push_back(lb);
        }
    }
}

void Abutre::Draw() {
    for (const auto& lb : lasers) {
        DrawRectangle((int)lb.pos.x, (int)lb.pos.y, 16, 5, SKYBLUE);
        DrawRectangle((int)lb.pos.x + 2, (int)lb.pos.y + 1, 12, 3, WHITE);
    }

    if (!isActive) return;

    Texture2D currentTex = texIdle;
    if (animState == MinionAnimState::HURT && texHurt.id > 0) {
        currentTex = texHurt;
    } else if (isAiming && texAim.id > 0) {
        currentTex = texAim;
    } else if (animState == MinionAnimState::WALK && texWalk.id > 0) {
        currentTex = texWalk;
    }

    if (currentTex.id > 0) {
        float srcW = (float)currentTex.width;
        float srcH = (float)currentTex.height;

        Rectangle srcRec = { 0.0f, 0.0f, facingRight ? srcW : -srcW, srcH };
        Rectangle destRec = { position.x, position.y, size.x, size.y };

        Color tint = WHITE;
        if (isInvulnerable && ((int)(invulnerableTimer * 20.0f) % 2 == 0)) {
            tint = Fade(RED, 0.6f);
        }

        DrawTexturePro(currentTex, srcRec, destRec, { 0.0f, 0.0f }, 0.0f, tint);
    }

    DrawRectangle((int)position.x, (int)position.y - 12, (int)size.x, 5, RED);
    float hpRatio = (float)health / (float)maxHealth;
    DrawRectangle((int)position.x, (int)position.y - 12, (int)(size.x * hpRatio), 5, GREEN);
}