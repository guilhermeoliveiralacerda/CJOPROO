#include "DrillerEnemy.h"
#include "raymath.h"
#include <cstdlib>

DrillerEnemy::DrillerEnemy(Vector2 startPos, float leftBound, float rightBound)
    : Enemy(startPos, { 95.0f, 105.0f }, PURPLE, 36),
      currentState(DrillerState::BURIED_WAITING),
      stateTimer(0.0f),
      moveSpeed(100.0f),
      chargeSpeed(260.0f), // Dash curto e controlado
      patrolLeft(leftBound),
      patrolRight(rightBound),
      facingRight(false),
      chargeDirection(-1.0f),
      chainChargesLeft(0),
      isInvulnerable(false),
      invulnerableTimer(0.0f),
      isDying(false),
      deathTimer(0.0f) {
    position.y = 390.0f;

    texWalk   = LoadTexture("assets/driller_walk.png");
    texAttack = LoadTexture("assets/driller_attack.png");
    texStun   = LoadTexture("assets/driller_stun.png");

    SetTextureFilter(texWalk, TEXTURE_FILTER_POINT);
    SetTextureFilter(texAttack, TEXTURE_FILTER_POINT);
    SetTextureFilter(texStun, TEXTURE_FILTER_POINT);
}

DrillerEnemy::~DrillerEnemy() {
    UnloadTexture(texWalk);
    UnloadTexture(texAttack);
    UnloadTexture(texStun);
}

void DrillerEnemy::StartEruption() {
    currentState = DrillerState::ERUPTING;
    stateTimer = 1.6f;
    isActive = true;
    SpawnDebris(40);
}

void DrillerEnemy::SpawnDebris(int count) {
    for (int i = 0; i < count; i++) {
        Debris d;
        d.pos = { position.x + size.x * 0.5f + (float)(rand() % 40 - 20), position.y + size.y - 10.0f };
        d.speed = { (float)(rand() % 240 - 120), -(float)(rand() % 200 + 80) };
        d.color = ((rand() % 2) == 0) ? Color{ 130, 75, 40, 255 } : Color{ 255, 140, 20, 255 };
        d.size = (float)(rand() % 5 + 3);
        debrisList.push_back(d);
    }
}

void DrillerEnemy::TakeDamage(int amount) {
    if (isDying || !isActive || isInvulnerable || IsErupting()) return;

    int finalDamage = (currentState == DrillerState::STUNNED) ? (amount + 1) : amount;
    health -= finalDamage;
    SpawnDebris(8);

    if (health <= 0) {
        health = 0;
        isDying = true;
        currentState = DrillerState::DYING;
        deathTimer = deathDuration;
        debrisList.clear();
        SpawnDebris(35);
    } else {
        isInvulnerable = true;
        invulnerableTimer = 0.28f;
    }
}

void DrillerEnemy::PullToFrontOfPlayer(Vector2 playerPos, Vector2 playerSize, bool playerFacingRight) {
    if (isDying || !isActive || IsErupting()) return;

    float offset = playerFacingRight ? (playerSize.x + 12.0f) : -(size.x + 12.0f);
    position.x = playerPos.x + offset;
    currentState = DrillerState::STUNNED;
    isStunned = true;
    // 2 segundos exatos de Stun como você pediu!
    stateTimer = 2.0f;
    facingRight = (playerPos.x > (position.x + size.x * 0.5f));
    SpawnDebris(12);
}

void DrillerEnemy::Update(float dt) {
    UpdateCombat(dt, { 0, 0 }, false);
}

void DrillerEnemy::UpdateCombat(float dt, Vector2 playerPos, bool isFrozen) {
    for (size_t i = 0; i < debrisList.size();) {
        debrisList[i].pos.x += debrisList[i].speed.x * dt;
        debrisList[i].pos.y += debrisList[i].speed.y * dt;
        debrisList[i].speed.y += 450.0f * dt;

        if (debrisList[i].pos.y > 390.0f) {
            debrisList.erase(debrisList.begin() + i);
        } else {
            i++;
        }
    }

    if (isDying) {
        deathTimer -= dt;
        if (deathTimer <= 0.0f) {
            isActive = false;
            debrisList.clear();
        }
        return;
    }

    if (!isActive) return;

    if (currentState == DrillerState::ERUPTING) {
        position.y -= 110.0f * dt;
        SpawnDebris(2);
        if (position.y <= 260.0f) {
            position.y = 260.0f;
            currentState = DrillerState::PATROL;
            stateTimer = 1.0f;
        }
        return;
    }

    if (currentState == DrillerState::BURIED_WAITING || isFrozen) {
        return;
    }

    if (isInvulnerable) {
        invulnerableTimer -= dt;
        if (invulnerableTimer <= 0.0f) isInvulnerable = false;
    }

    stateTimer -= dt;
    bool enraged = IsEnraged();

    // TRAVA DE SEGURANÇA ABSOLUTA PARA NUNCA SUMIR DA TELA
    if (position.x < 50.0f) position.x = 50.0f;
    if (position.x > patrolRight) position.x = patrolRight;

    switch (currentState) {
        case DrillerState::PATROL: {
            isStunned = false;
            facingRight = (playerPos.x > (position.x + size.x * 0.5f));
            float dir = facingRight ? 1.0f : -1.0f;
            float currentMove = enraged ? (moveSpeed * 1.2f) : moveSpeed;
            position.x += dir * currentMove * dt;

            if (stateTimer <= 0.0f) {
                currentState = DrillerState::CHARGE_WINDUP;
                stateTimer = enraged ? 0.55f : 0.70f;
                chargeDirection = facingRight ? 1.0f : -1.0f;
                chainChargesLeft = enraged ? 2 : 1; // Dash mais curto e controlado
            }
            break;
        }

        case DrillerState::CHARGE_WINDUP: {
            facingRight = (playerPos.x > (position.x + size.x * 0.5f));
            chargeDirection = facingRight ? 1.0f : -1.0f;
            SpawnDebris(2);
            if (stateTimer <= 0.0f) {
                currentState = DrillerState::CHARGING;
                stateTimer = 0.75f; // Duração curta do dash para não sumir da tela
            }
            break;
        }

        case DrillerState::CHARGING: {
            float currentCharge = enraged ? 330.0f : chargeSpeed;
            position.x += chargeDirection * currentCharge * dt;
            SpawnDebris(2);

            // Ao terminar o tempo do dash ou bater nas bordas, entra direto no STUN de 2 segundos!
            if (position.x <= 50.0f || position.x >= patrolRight || stateTimer <= 0.0f) {
                currentState = DrillerState::STUNNED;
                isStunned = true;
                stateTimer = 2.0f; // 2 segundos cravados de Stun exposto para o Lion-O bater!
            }
            break;
        }

        case DrillerState::STUNNED: {
            isStunned = true;
            if (stateTimer <= 0.0f) {
                isStunned = false;
                currentState = DrillerState::PATROL;
                stateTimer = 1.5f;
            }
            break;
        }

        default:
            break;
    }
}

void DrillerEnemy::Draw() {
    for (const auto& d : debrisList) {
        DrawRectangleV(d.pos, { d.size, d.size }, d.color);
    }

    if (!isActive || currentState == DrillerState::BURIED_WAITING) return;

    Texture2D currentTex = texWalk;
    if (isDying || currentState == DrillerState::STUNNED) {
        currentTex = texStun;
    } else if (currentState == DrillerState::CHARGE_WINDUP || currentState == DrillerState::CHARGING || currentState == DrillerState::ERUPTING) {
        currentTex = texAttack;
    }

    float srcW = (float)currentTex.width;
    float srcH = (float)currentTex.height;

    Rectangle srcRec = { 0.0f, 0.0f, facingRight ? srcW : -srcW, srcH };

    Vector2 renderPos = position;
    if (isDying || currentState == DrillerState::CHARGE_WINDUP) {
        renderPos.x += (float)(rand() % 6 - 3);
    }
    Rectangle destRec = { renderPos.x, renderPos.y, size.x, size.y };

    Color tint = WHITE;
    if (isDying) {
        int flash = (int)(deathTimer * 20.0f) % 2;
        tint = (flash == 0) ? Fade(RED, 0.8f) : RAYWHITE;
    } else if (isInvulnerable && ((int)(invulnerableTimer * 20.0f) % 2 == 0)) {
        tint = Fade(RED, 0.7f);
    } else if (IsEnraged()) {
        tint = Color{ 255, 190, 170, 255 };
    }

    DrawTexturePro(currentTex, srcRec, destRec, { 0.0f, 0.0f }, 0.0f, tint);

    if (currentState != DrillerState::ERUPTING && !isDying) {
        if (IsEnraged()) {
            DrawText("FURIA!", (int)position.x + 22, (int)position.y - 28, 12, RED);
        }
        DrawRectangle((int)position.x + 5, (int)position.y - 14, (int)size.x - 10, 6, RED);
        float hpRatio = (float)health / (float)maxHealth;
        DrawRectangle((int)position.x + 5, (int)position.y - 14, (int)((size.x - 10) * hpRatio), 6, IsEnraged() ? ORANGE : GREEN);
    }
}