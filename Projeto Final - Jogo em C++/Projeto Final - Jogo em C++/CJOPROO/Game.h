#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "Player.h"
#include "DrillerEnemy.h"
#include "Simiano.h"
#include "Chacal.h"
#include "Abutre.h"
#include "DialogueManager.h"
#include "Item.h"

enum class IntroStep {
    CANYON_SHOWCASE,
    LION_FALLING,
    TUTORIAL_MOVE,
    TUTORIAL_JUMP,
    TUTORIAL_ATTACK,
    SIMIANO_ENTRANCE,
    INTRO_SIMIANO,
    FIGHTING_SIMIANO,
    CHACAL_ENTRANCE,
    INTRO_CHACAL,
    FIGHTING_CHACAL,
    ABUTRE_ENTRANCE,
    INTRO_ABUTRE,
    FIGHTING_ABUTRE,
    CLAW_UNLOCKED,
    TUTORIAL_CLAW_SHOOT,
    WAITING_CLAW_TIMER,
    DRILLER_ERUPTION,
    INTRO_DRILLER,
    DRILLER_BATTLE,
    SWORD_TESTING,
    STAGE_FINISHED
};

enum class GameState {
    INTRO_AND_TUTORIAL,
    PLAYING,
    STAGE_CLEAR,
    GAME_OVER
};

class Game {
private:
    const int virtualWidth = 800;
    const int virtualHeight = 450;
    const float worldWidth = 5600.0f;

    RenderTexture2D target;
    float renderScale;
    Vector2 renderRecOrigin;
    Camera2D camera;

    float screenShakeTimer;
    float screenShakeIntensity;

    bool isCustomFullscreen;
    int savedWindowWidth;
    int savedWindowHeight;
    Vector2 savedWindowPos;

    Texture2D texBackground;

    GameState state;
    IntroStep step;
    float timer;

    Vector2 lionIntroPos;
    float lionFallSpeed;
    bool lionLanded;

    float tutorialWalkDistance;
    bool tutorialJumpDone;
    float jumpLandingDelay;
    bool tutorialAttackDone;
    float attackFinishDelay;

    float clawTimer;
    bool clawFired;

    bool simianoDefeated;
    bool chacalDefeated;
    bool abutreDefeated;

    Player* player;
    Simiano* simiano;
    Chacal* chacal;
    Abutre* abutre;
    DrillerEnemy* driller;
    DialogueManager dialogue;

    Item* clawItem;
    Item* swordItem;
    bool drillerDefeated;
    float swordTestTimer;

    Sound sndPunch;
    Sound sndClawShoot;
    Sound sndClawHit;
    Sound sndLionHurt;
    Sound sndDrillerDeath;
    Sound sndSwordPickup;
    Music bgmCanyon;
    bool bgmLoaded;

    void CalculateLetterbox();
    void ResetGame();
    void ToggleCustomFullscreen();
    void TriggerShake(float duration, float intensity);
    void DrawTextOutlined(const char* text, int posX, int posY, int fontSize, Color textColor, Color outlineColor);

public:
    Game();
    ~Game();

    void Run();
    void Update(float dt);
    void Draw();
};

#endif