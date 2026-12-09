#ifndef DRILLER_ENEMY_H
#define DRILLER_ENEMY_H

#include "Enemy.h"
#include <vector>

enum class DrillerState {
    BURIED_WAITING,
    ERUPTING,
    PATROL,
    CHARGE_WINDUP,
    CHARGING,
    STUNNED,
    DYING
};

struct Debris {
    Vector2 pos;
    Vector2 speed;
    Color color;
    float size;
};

class DrillerEnemy : public Enemy {
private:
    DrillerState currentState;
    float stateTimer;

    float moveSpeed;
    float chargeSpeed;
    float patrolLeft;
    float patrolRight;
    bool facingRight;
    float chargeDirection;
    int chainChargesLeft; // Permite dar vários dashes seguidos!

    bool isInvulnerable;
    float invulnerableTimer;

    bool isDying;
    float deathTimer;
    const float deathDuration = 1.0f;

    std::vector<Debris> debrisList;

    Texture2D texWalk;
    Texture2D texAttack;
    Texture2D texStun;

    void SpawnDebris(int count);

public:
    DrillerEnemy(Vector2 startPos, float leftBound, float rightBound);
    ~DrillerEnemy() override;

    void Update(float dt) override;
    void UpdateCombat(float dt, Vector2 playerPos, bool isFrozen = false);
    void Draw() override;
    void TakeDamage(int amount) override;

    void StartEruption();
    void SetPosition(Vector2 pos) { position = pos; }
    void PullToFrontOfPlayer(Vector2 playerPos, Vector2 playerSize, bool playerFacingRight);

    bool IsEnraged() const { return health <= (maxHealth / 2); }
    bool IsDying() const { return isDying; }
    bool IsErupting() const { return currentState == DrillerState::ERUPTING || currentState == DrillerState::BURIED_WAITING; }
    DrillerState GetState() const { return currentState; }
};

#endif