#ifndef CHACAL_H
#define CHACAL_H

#include "Minion.h"

class Chacal : public Minion {
private:
    float dashTimer;

public:
    Chacal(Vector2 startPos);
    ~Chacal() override = default;

    void Update(float dt) override;
    void UpdateCombat(float dt, Vector2 playerPos) override;
};

#endif