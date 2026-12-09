#ifndef ABUTRE_H
#define ABUTRE_H

#include "Minion.h"
#include <vector>

struct LaserBeam {
    Vector2 pos;
    float speedX;
    bool active;
};

class Abutre : public Minion {
private:
    Texture2D texAim;
    float shootCooldown;
    bool isAiming;
    std::vector<LaserBeam> lasers;

public:
    Abutre(Vector2 startPos);
    ~Abutre() override;

    void Update(float dt) override;
    void UpdateCombat(float dt, Vector2 playerPos) override;
    void Draw() override;

    const std::vector<LaserBeam>& GetLasers() const { return lasers; }
    void ClearLaser(size_t index);
};

#endif