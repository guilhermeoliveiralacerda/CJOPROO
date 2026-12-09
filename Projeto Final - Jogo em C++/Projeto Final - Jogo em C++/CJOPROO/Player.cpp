#include "Player.h"
#include <cmath>

const float FLOOR_Y = 380.0f;
const float GRAVITY = 980.0f;
const float MAP_MAX_X = 5500.0f; // Destravado para correr os 5600px inteiros!

Player::Player(Vector2 startPos)
    : Entity(startPos, { 44.0f, 84.0f }, RED),
      velocity({ 0.0f, 0.0f }),
      moveSpeed(240.0f),
      jumpForce(460.0f),
      isGrounded(false),
      facingRight(true),
      currentWeapon(WeaponState::UNARMED),
      health(10),
      maxHealth(10),
      isInvulnerable(false),
      invulnerableTimer(0.0f),
      isAttacking(false),
      attackTimer(0.0f),
      attackHitbox({ 0, 0, 0, 0 }),
      isClawShooting(false),
      clawPos({ 0, 0 }),
      clawDistance(0.0f),
      clawRetracting(false),
      clawCooldown(0.0f) {
    position.y = FLOOR_Y - size.y;

    texIdle  = LoadTexture("assets/lion_idle.png");
    texRun   = LoadTexture("assets/lion_run.png");
    texJump  = LoadTexture("assets/lion_jump.png");
    texClaw  = LoadTexture("assets/lion_claw.png");
    texSlash = LoadTexture("assets/lion_slash.png");
    texHurt  = LoadTexture("assets/lion_hurt.png");

    SetTextureFilter(texIdle, TEXTURE_FILTER_POINT);
    SetTextureFilter(texRun, TEXTURE_FILTER_POINT);
    SetTextureFilter(texJump, TEXTURE_FILTER_POINT);
    SetTextureFilter(texClaw, TEXTURE_FILTER_POINT);
    SetTextureFilter(texSlash, TEXTURE_FILTER_POINT);
    SetTextureFilter(texHurt, TEXTURE_FILTER_POINT);
}

Player::~Player() {
    UnloadTexture(texIdle);
    UnloadTexture(texRun);
    UnloadTexture(texJump);
    UnloadTexture(texClaw);
    UnloadTexture(texSlash);
    UnloadTexture(texHurt);
}

void Player::TakeDamage(int amount) {
    if (isInvulnerable || health <= 0) return;

    health -= amount;
    if (health < 0) health = 0;
    isInvulnerable = true;
    invulnerableTimer = invulnerableDuration;
}

void Player::Update(float dt) {
    if (invulnerableTimer > 0.0f) {
        invulnerableTimer -= dt;
        if (invulnerableTimer <= 0.0f) {
            isInvulnerable = false;
        }
    }

    if (clawCooldown > 0.0f) {
        clawCooldown -= dt;
        if (clawCooldown < 0.0f) clawCooldown = 0.0f;
    }

    // Tranco de dano
    if (invulnerableTimer > (invulnerableDuration - 0.18f)) {
        position.x += (facingRight ? -120.0f : 120.0f) * dt;
        velocity.y += GRAVITY * dt;
        position.y += velocity.y * dt;
        if (position.y >= FLOOR_Y - size.y) {
            position.y = FLOOR_Y - size.y;
            velocity.y = 0.0f;
            isGrounded = true;
        }
        return;
    }

    // Movimento livre por todo o mapa
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
        position.x -= moveSpeed * dt;
        facingRight = false;
    }
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
        position.x += moveSpeed * dt;
        facingRight = true;
    }

    // Limites de segurança do mapa estendido
    if (position.x < 30.0f) position.x = 30.0f;
    if (position.x > MAP_MAX_X) position.x = MAP_MAX_X;

    // Pulo
    if ((IsKeyPressed(KEY_W) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP)) && isGrounded) {
        velocity.y = -jumpForce;
        isGrounded = false;
    }

    velocity.y += GRAVITY * dt;
    position.y += velocity.y * dt;

    if (position.y >= FLOOR_Y - size.y) {
        position.y = FLOOR_Y - size.y;
        velocity.y = 0.0f;
        isGrounded = true;
    }

    // Soco corpo a corpo [J]
    if (IsKeyPressed(KEY_J) && !isAttacking) {
        isAttacking = true;
        attackTimer = 0.22f;

        float reach = 50.0f;
        attackHitbox = {
            facingRight ? (position.x + size.x) : (position.x - reach),
            position.y + 15.0f,
            reach,
            size.y - 25.0f
        };
    }

    if (isAttacking) {
        attackTimer -= dt;
        if (attackTimer <= 0.0f) {
            isAttacking = false;
            attackHitbox = { 0, 0, 0, 0 };
        }
    }

    // Disparo da Garra [K]
    if (IsKeyPressed(KEY_K) && CanUseClaw() && !isClawShooting) {
        isClawShooting = true;
        clawRetracting = false;
        clawDistance = 0.0f;

        clawPos = {
            facingRight ? (position.x + size.x + 12.0f) : (position.x - 12.0f),
            position.y + 36.0f
        };
        clawCooldown = clawMaxCooldown;
    }

    if (isClawShooting) {
        Vector2 armAnchor = {
            facingRight ? (position.x + size.x - 4.0f) : (position.x + 4.0f),
            position.y + 36.0f
        };

        if (!clawRetracting) {
            clawDistance += clawSpeed * dt;
            clawPos.x = armAnchor.x + (facingRight ? clawDistance : -clawDistance);
            clawPos.y = armAnchor.y;

            if (clawDistance >= clawMaxDistance) {
                clawRetracting = true;
            }
        } else {
            clawDistance -= clawSpeed * dt * 1.6f;
            clawPos.x = armAnchor.x + (facingRight ? clawDistance : -clawDistance);
            clawPos.y = armAnchor.y;

            if (clawDistance <= 0.0f) {
                isClawShooting = false;
                clawRetracting = false;
            }
        }
    }
}

void Player::Draw() {
    if (isClawShooting) {
        Vector2 armAnchor = {
            facingRight ? (position.x + size.x - 4.0f) : (position.x + 4.0f),
            position.y + 36.0f
        };
        DrawLineEx(armAnchor, clawPos, 3.5f, GOLD);
        DrawCircleV(clawPos, 8.0f, ORANGE);
        DrawCircleV(clawPos, 4.0f, RED);
    }

    Texture2D currentTex = texIdle;

    if (isInvulnerable && invulnerableTimer > (invulnerableDuration - 0.35f)) {
        currentTex = texHurt;
    } else if (isClawShooting) {
        currentTex = texClaw;
    } else if (!isGrounded) {
        currentTex = texJump;
    } else if (isAttacking) {
        if (currentWeapon == WeaponState::AWAKENED_SWORD) {
            currentTex = texSlash;
        } else {
            currentTex = texClaw;
        }
    } else if (IsKeyDown(KEY_A) || IsKeyDown(KEY_D) || IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_RIGHT)) {
        currentTex = texRun;
    }

    float srcW = (float)currentTex.width;
    float srcH = (float)currentTex.height;

    Rectangle sourceRec = {
        0.0f,
        0.0f,
        facingRight ? srcW : -srcW,
        srcH
    };

    float displayHeight = 110.0f;
    float displayWidth = displayHeight * (srcW / srcH);

    Rectangle destRec = {
        position.x - (displayWidth - size.x) / 2.0f,
        position.y - (displayHeight - size.y),
        displayWidth,
        displayHeight
    };

    Color tint = WHITE;
    if (isInvulnerable) {
        if (((int)(invulnerableTimer * 14.0f) % 2) == 0) {
            tint = Color{ 255, 100, 100, 180 };
        } else {
            tint = Color{ 255, 255, 255, 120 };
        }
    }

    DrawTexturePro(currentTex, sourceRec, destRec, { 0.0f, 0.0f }, 0.0f, tint);
}