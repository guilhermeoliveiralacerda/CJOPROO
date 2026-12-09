#ifndef SIMIANO_H
#define SIMIANO_H

#include "Minion.h"

class Simiano : public Minion {
public:
    Simiano(Vector2 startPos);
    ~Simiano() override = default;

    void Update(float dt) override;
    void UpdateCombat(float dt, Vector2 playerPos) override;
};

#endif