#include "Game.h"
#include <algorithm>
#include <cstdlib>

Game::Game()
    : isCustomFullscreen(false),
      savedWindowWidth(1280),
      savedWindowHeight(720),
      savedWindowPos({ 100, 100 }),
      screenShakeTimer(0.0f),
      screenShakeIntensity(0.0f),
      state(GameState::INTRO_AND_TUTORIAL),
      step(IntroStep::CANYON_SHOWCASE),
      timer(0.0f),
      lionIntroPos({ 120.0f, -120.0f }),
      lionFallSpeed(0.0f),
      lionLanded(false),
      tutorialWalkDistance(0.0f),
      tutorialJumpDone(false),
      jumpLandingDelay(0.0f),
      tutorialAttackDone(false),
      attackFinishDelay(0.0f),
      clawTimer(8.0f),
      clawFired(false),
      simianoDefeated(false),
      chacalDefeated(false),
      abutreDefeated(false),
      player(nullptr),
      simiano(nullptr),
      chacal(nullptr),
      abutre(nullptr),
      driller(nullptr),
      clawItem(nullptr),
      swordItem(nullptr),
      drillerDefeated(false),
      swordTestTimer(12.0f),
      bgmLoaded(false) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(savedWindowWidth, savedWindowHeight, "ThunderCats: O Olho de Thundera - IFSP-CJO");

    InitAudioDevice();

    int monitor = GetCurrentMonitor();
    int monW = GetMonitorWidth(monitor);
    int monH = GetMonitorHeight(monitor);
    SetWindowPosition((monW - savedWindowWidth) / 2, (monH - savedWindowHeight) / 2);

    SetTargetFPS(60);

    target = LoadRenderTexture(virtualWidth, virtualHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);

    texBackground = LoadTexture("assets/bg_canyon.png");
    if (texBackground.id > 0) {
        SetTextureFilter(texBackground, TEXTURE_FILTER_POINT);
    }

    sndPunch        = LoadSound("assets/sfx_punch.ogg");
    sndClawShoot    = LoadSound("assets/sfx_claw_shoot.ogg");
    sndClawHit      = LoadSound("assets/sfx_claw_hit.ogg");
    sndLionHurt     = LoadSound("assets/sfx_lion_hurt.ogg");
    sndDrillerDeath = LoadSound("assets/sfx_driller_death.ogg");
    sndSwordPickup  = LoadSound("assets/sfx_sword_pickup.ogg");

    if (FileExists("assets/music_canyon.mp3")) {
        bgmCanyon = LoadMusicStream("assets/music_canyon.mp3");
        SetMusicVolume(bgmCanyon, 0.55f);
        PlayMusicStream(bgmCanyon);
        bgmLoaded = true;
    }

    camera.target = { 0.0f, 0.0f };
    camera.offset = { (float)virtualWidth * 0.5f, (float)virtualHeight * 0.5f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    dialogue.Init();
    CalculateLetterbox();
    ResetGame();
}

Game::~Game() {
    delete player;
    delete driller;
    delete simiano;
    delete chacal;
    delete abutre;
    delete clawItem;
    delete swordItem;

    if (texBackground.id > 0) UnloadTexture(texBackground);
    UnloadRenderTexture(target);

    UnloadSound(sndPunch);
    UnloadSound(sndClawShoot);
    UnloadSound(sndClawHit);
    UnloadSound(sndLionHurt);
    UnloadSound(sndDrillerDeath);
    UnloadSound(sndSwordPickup);

    if (bgmLoaded) UnloadMusicStream(bgmCanyon);

    CloseAudioDevice();
    CloseWindow();
}

void Game::ToggleCustomFullscreen() {
    int monitor = GetCurrentMonitor();
    if (!isCustomFullscreen) {
        savedWindowWidth = GetScreenWidth();
        savedWindowHeight = GetScreenHeight();
        savedWindowPos = GetWindowPosition();

        SetWindowState(FLAG_WINDOW_UNDECORATED);
        SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
        SetWindowPosition(0, 0);
        isCustomFullscreen = true;
    } else {
        ClearWindowState(FLAG_WINDOW_UNDECORATED);
        SetWindowSize(savedWindowWidth, savedWindowHeight);
        SetWindowPosition((int)savedWindowPos.x, (int)savedWindowPos.y);
        isCustomFullscreen = false;
    }
    CalculateLetterbox();
}

void Game::CalculateLetterbox() {
    float screenW = (float)GetScreenWidth();
    float screenH = (float)GetScreenHeight();

    float scaleX = screenW / (float)virtualWidth;
    float scaleY = screenH / (float)virtualHeight;
    renderScale = std::min(scaleX, scaleY);

    renderRecOrigin.x = (screenW - ((float)virtualWidth * renderScale)) * 0.5f;
    renderRecOrigin.y = (screenH - ((float)virtualHeight * renderScale)) * 0.5f;
}

void Game::TriggerShake(float duration, float intensity) {
    screenShakeTimer = duration;
    screenShakeIntensity = intensity;
}

void Game::ResetGame() {
    delete player;
    delete driller;
    delete simiano;
    delete chacal;
    delete abutre;
    delete clawItem;
    delete swordItem;

    lionIntroPos = { 120.0f, -120.0f };
    lionFallSpeed = 0.0f;
    lionLanded = false;

    tutorialWalkDistance = 0.0f;
    tutorialJumpDone = false;
    jumpLandingDelay = 0.0f;
    tutorialAttackDone = false;
    attackFinishDelay = 0.0f;

    clawTimer = 8.0f;
    clawFired = false;
    simianoDefeated = false;
    chacalDefeated = false;
    abutreDefeated = false;
    drillerDefeated = false;
    swordTestTimer = 12.0f;
    screenShakeTimer = 0.0f;

    player = new Player(lionIntroPos);

    simiano = new Simiano({ -2000.0f, 265.0f });
    simiano->SetActive(false);

    chacal = new Chacal({ -2000.0f, 275.0f });
    chacal->SetActive(false);

    abutre = new Abutre({ -2000.0f, 280.0f });
    abutre->SetActive(false);

    driller = new DrillerEnemy({ -2000.0f, 390.0f }, 50.0f, worldWidth - 100.0f);
    driller->SetActive(false);

    clawItem = nullptr;
    swordItem = nullptr;

    camera.target = { (float)virtualWidth * 0.5f, (float)virtualHeight * 0.5f };

    state = GameState::INTRO_AND_TUTORIAL;
    step = IntroStep::CANYON_SHOWCASE;
    timer = 0.0f;
}

void Game::DrawTextOutlined(const char* text, int posX, int posY, int fontSize, Color textColor, Color outlineColor) {
    DrawText(text, posX - 1, posY, fontSize, outlineColor);
    DrawText(text, posX + 1, posY, fontSize, outlineColor);
    DrawText(text, posX, posY - 1, fontSize, outlineColor);
    DrawText(text, posX, posY + 1, fontSize, outlineColor);
    DrawText(text, posX, posY, fontSize, textColor);
}

void Game::Run() {
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        Update(dt);
        Draw();
    }
}

void Game::Update(float dt) {
    if (bgmLoaded) UpdateMusicStream(bgmCanyon);
    if (IsWindowResized()) CalculateLetterbox();
    if (IsKeyPressed(KEY_F11)) ToggleCustomFullscreen();

    if (IsKeyPressed(KEY_R) || (state == GameState::GAME_OVER && (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)))) {
        ResetGame();
        return;
    }

    if (state == GameState::GAME_OVER || state == GameState::STAGE_CLEAR) {
        return;
    }

    if (player && player->GetHealth() <= 0) {
        PlaySound(sndLionHurt);
        state = GameState::GAME_OVER;
        return;
    }

    // Câmera sempre acompanha o Lion-O pelo mapa de 5600px
    if (step != IntroStep::CANYON_SHOWCASE && step != IntroStep::LION_FALLING) {
        float targetCamX = player->GetPosition().x + 120.0f;
        float minCamX = (float)virtualWidth * 0.5f;
        float maxCamX = worldWidth - ((float)virtualWidth * 0.5f);
        targetCamX = std::max(minCamX, std::min(targetCamX, maxCamX));
        camera.target.x += (targetCamX - camera.target.x) * 0.12f;
        camera.target.y = (float)virtualHeight * 0.5f;
    }

    if (screenShakeTimer > 0.0f) {
        screenShakeTimer -= dt;
        camera.target.x += ((float)(rand() % 100 - 50) / 50.0f) * screenShakeIntensity;
        camera.target.y += ((float)(rand() % 100 - 50) / 50.0f) * screenShakeIntensity;
    }

    dialogue.Update(dt);
    if (dialogue.IsActive()) {
        return;
    }

    // =========================================================
    // 1. ABERTURA, TUTORIAIS E ENTRADA DE MUTANTES
    // =========================================================
    if (state == GameState::INTRO_AND_TUTORIAL) {
        timer += dt;

        if (step == IntroStep::CANYON_SHOWCASE) {
            camera.target = { (float)virtualWidth * 0.5f, (float)virtualHeight * 0.5f };
            if (timer >= 2.0f) step = IntroStep::LION_FALLING;
            return;
        }

        if (step == IntroStep::LION_FALLING) {
            lionFallSpeed += 820.0f * dt;
            lionIntroPos.y += lionFallSpeed * dt;

            const float groundY = 296.0f;
            if (lionIntroPos.y >= groundY) {
                lionIntroPos.y = groundY;
                if (!lionLanded) {
                    lionLanded = true;
                    PlaySound(sndPunch);
                    TriggerShake(0.25f, 5.0f);
                }
                player->SetPosition(lionIntroPos);

                if (timer >= 3.2f) {
                    step = IntroStep::TUTORIAL_MOVE;
                    dialogue.StartDialogue({
                        { "JAGA", "Lion-O... acorde! Nossa nave colidiu contra as rochas deste mundo." },
                        { "JAGA", "Levante-se! Use [A] e [D] ou as SETAS para explorar a ravina." }
                    });
                }
            } else {
                player->SetPosition(lionIntroPos);
            }
            return;
        }

        bool isEnemyEntering = (step == IntroStep::SIMIANO_ENTRANCE ||
                                step == IntroStep::CHACAL_ENTRANCE  ||
                                step == IntroStep::ABUTRE_ENTRANCE);

        if (!isEnemyEntering) {
            player->Update(dt);
        } else {
            // Garante que o Lion-O nunca fique travado na pose de soco enquanto espera o inimigo entrar!
            player->ForceIdle();
        }

        // Tutorial 1: Andar
        if (step == IntroStep::TUTORIAL_MOVE) {
            if (IsKeyDown(KEY_A) || IsKeyDown(KEY_D) || IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_RIGHT)) {
                tutorialWalkDistance += dt;
            }
            if (tutorialWalkDistance >= 1.0f) {
                player->ForceIdle();
                step = IntroStep::TUTORIAL_JUMP;
                dialogue.StartDialogue({
                    { "JAGA", "Excelente! Agora use [W] ou [ESPACO] para saltar sobre as pedras." }
                });
            }
        }
        // Tutorial 2: Pular
        else if (step == IntroStep::TUTORIAL_JUMP) {
            if (!tutorialJumpDone) {
                if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP)) {
                    tutorialJumpDone = true;
                }
            } else {
                if (player->GetPosition().y >= 290.0f) {
                    jumpLandingDelay += dt;
                    if (jumpLandingDelay >= 0.35f) {
                        player->ForceIdle();
                        step = IntroStep::TUTORIAL_ATTACK;
                        dialogue.StartDialogue({
                            { "JAGA", "Otimo salto! Mesmo desarmado, use a forca dos ThunderCats." },
                            { "JAGA", "Pressione [J] para deferir um golpe com seus punhos!" }
                        });
                    }
                }
            }
        }
        // Tutorial 3: Atacar
        else if (step == IntroStep::TUTORIAL_ATTACK) {
            if (!tutorialAttackDone) {
                if (IsKeyPressed(KEY_J)) {
                    PlaySound(sndPunch);
                    tutorialAttackDone = true;
                }
            } else {
                attackFinishDelay += dt;
                if (attackFinishDelay >= 0.65f) {
                    player->ForceIdle();
                    step = IntroStep::SIMIANO_ENTRANCE;
                    float rightEdge = camera.target.x + 430.0f;
                    simiano->ResetEnemy({ rightEdge, 265.0f }, 7);
                }
            }
        }
        // ENTRADA DO SIMIANO
        else if (step == IntroStep::SIMIANO_ENTRANCE) {
            simiano->WalkEntrance(dt, 180.0f);
            float stopX = player->GetPosition().x + 240.0f;
            if (simiano->GetPosition().x <= stopX) {
                simiano->SetPosition({ stopX, 265.0f });
                simiano->StopAtIdle();
                step = IntroStep::INTRO_SIMIANO;
                dialogue.StartDialogue({
                    { "JAGA", "Cuidado! Os Mutantes de Plun-Darr chegaram a ravina!" },
                    { "JAGA", "Aquele e o SIMIANO! Ele golpeia pesado com a maca de ferro. Derrote-o!" }
                });
            }
        }
        else if (step == IntroStep::INTRO_SIMIANO) {
            step = IntroStep::FIGHTING_SIMIANO;
            state = GameState::PLAYING;
        }
        // ENTRADA DO CHACAL
        else if (step == IntroStep::CHACAL_ENTRANCE) {
            chacal->WalkEntrance(dt, 200.0f);
            float stopX = player->GetPosition().x + 240.0f;
            if (chacal->GetPosition().x <= stopX) {
                chacal->SetPosition({ stopX, 275.0f });
                chacal->StopAtIdle();
                step = IntroStep::INTRO_CHACAL;
                dialogue.StartDialogue({
                    { "JAGA", "O ardiloso CHACAL surge da poeira!" },
                    { "JAGA", "Ele e agil e perfura com a lanca! Salte sobre ele com [W] para contra-atacar!" }
                });
            }
        }
        else if (step == IntroStep::INTRO_CHACAL) {
            step = IntroStep::FIGHTING_CHACAL;
            state = GameState::PLAYING;
        }
        // ENTRADA DO ABUTRE
        else if (step == IntroStep::ABUTRE_ENTRANCE) {
            abutre->WalkEntrance(dt, 180.0f);
            float stopX = player->GetPosition().x + 270.0f;
            if (abutre->GetPosition().x <= stopX) {
                abutre->SetPosition({ stopX, 280.0f });
                abutre->StopAtIdle();
                step = IntroStep::INTRO_ABUTRE;
                dialogue.StartDialogue({
                    { "JAGA", "O Chacal fugiu! Agora e o cientista mutante: o perigoso ABUTRE!" },
                    { "JAGA", "Ele dispara lasers a distancia! Aproxime-se e acerte-o com forca!" }
                });
            }
        }
        else if (step == IntroStep::INTRO_ABUTRE) {
            step = IntroStep::FIGHTING_ABUTRE;
            state = GameState::PLAYING;
        }
        return;
    }

    // =========================================================
    // 2. TUTORIAL DA GARRA (ESPERA A GARRA VOLTAR PRO ESCUDO ANTES DO DIÁLOGO!)
    // =========================================================
    if (step == IntroStep::TUTORIAL_CLAW_SHOOT) {
        player->Update(dt);

        if (!clawFired) {
            if (IsKeyPressed(KEY_K)) {
                PlaySound(sndClawShoot);
                clawFired = true;
            }
        } else {
            // SÓ ABRE O DIÁLOGO DEPOIS QUE A ANIMAÇÃO DA GARRA TERMINA DE VOLTAR!
            if (!player->IsClawShooting()) {
                player->ForceIdle();
                clawTimer = 8.0f;
                step = IntroStep::WAITING_CLAW_TIMER;
                dialogue.StartDialogue({
                    { "JAGA", "Disparo perfeito! O mecanismo da garra entrou em recarga." },
                    { "JAGA", "Ande pela ravina por 8 segundos enquanto a barra no topo recarrega!" }
                });
            }
        }
        return;
    }

    // CONTAGEM DE 8 SEGUNDOS
    if (step == IntroStep::WAITING_CLAW_TIMER) {
        player->Update(dt);
        clawTimer -= dt;

        if (clawTimer <= 0.0f) {
            clawTimer = 0.0f;
            player->ForceIdle();
            step = IntroStep::DRILLER_ERUPTION;
            float spawnX = player->GetPosition().x + 260.0f;
            driller->ResetEnemy({ spawnX, 390.0f }, 36); // 36 HP de Chefe!
            driller->StartEruption();
            TriggerShake(1.8f, 8.0f);
            PlaySound(sndDrillerDeath);
        }
        return;
    }

    // ERUPÇÃO DO BROCA
    if (step == IntroStep::DRILLER_ERUPTION) {
        TriggerShake(0.15f, 5.0f);
        driller->UpdateCombat(dt, player->GetPosition(), false);
        if (!driller->IsErupting()) {
            step = IntroStep::INTRO_DRILLER;
            dialogue.StartDialogue({
                { "JAGA", "A terra se partiu! E 'O Broca', a besta cibernetica escavadora!" },
                { "JAGA", "A armadura dele e pesada! Salte sobre as investidas com [W] e puxe-o com [K]!" }
            });
        }
        return;
    }

    if (step == IntroStep::INTRO_DRILLER) {
        step = IntroStep::DRILLER_BATTLE;
        state = GameState::PLAYING;
        return;
    }

    // =========================================================
    // 3. LOOP PRINCIPAL DE COMBATE
    // =========================================================
    player->Update(dt);

    // ---- ONDA 1: SIMIANO ----
    if (step == IntroStep::FIGHTING_SIMIANO && simiano) {
        if (simiano->IsActive()) {
            simiano->UpdateCombat(dt, player->GetPosition());

            if (player->IsAttacking() && CheckCollisionRecs(player->GetAttackHitbox(), simiano->GetBounds())) {
                PlaySound(sndPunch);
                simiano->TakeDamage(1);
            }

            if (player->GetPosition().y >= 282.0f && simiano->IsActive() && CheckCollisionRecs(player->GetBounds(), simiano->GetBounds())) {
                if (!player->IsInvulnerable()) PlaySound(sndLionHurt);
                player->TakeDamage(1);
            }
        }

        if (!simiano->IsActive() && !simianoDefeated) {
            simianoDefeated = true;
            player->ForceIdle(); // Destrava a pose de soco do Lion-O imediatamente!
            state = GameState::INTRO_AND_TUTORIAL;
            step = IntroStep::CHACAL_ENTRANCE;
            float rightEdge = camera.target.x + 430.0f;
            chacal->ResetEnemy({ rightEdge, 275.0f }, 5);
        }
    }

    // ---- ONDA 2: CHACAL ----
    else if (step == IntroStep::FIGHTING_CHACAL && chacal) {
        if (chacal->IsActive()) {
            chacal->UpdateCombat(dt, player->GetPosition());

            if (player->IsAttacking() && CheckCollisionRecs(player->GetAttackHitbox(), chacal->GetBounds())) {
                PlaySound(sndPunch);
                chacal->TakeDamage(1);
            }

            if (player->GetPosition().y >= 282.0f && chacal->IsActive() && CheckCollisionRecs(player->GetBounds(), chacal->GetBounds())) {
                if (!player->IsInvulnerable()) PlaySound(sndLionHurt);
                player->TakeDamage(1);
            }
        }

        if (!chacal->IsActive() && !chacalDefeated) {
            chacalDefeated = true;
            player->ForceIdle(); // Destrava a pose de soco do Lion-O!
            state = GameState::INTRO_AND_TUTORIAL;
            step = IntroStep::ABUTRE_ENTRANCE;
            float rightEdge = camera.target.x + 430.0f;
            abutre->ResetEnemy({ rightEdge, 280.0f }, 4);
        }
    }

    // ---- ONDA 3: ABUTRE ----
    else if (step == IntroStep::FIGHTING_ABUTRE && abutre) {
        if (abutre->IsActive()) {
            abutre->UpdateCombat(dt, player->GetPosition());

            if (player->IsAttacking() && CheckCollisionRecs(player->GetAttackHitbox(), abutre->GetBounds())) {
                PlaySound(sndPunch);
                abutre->TakeDamage(1);
            }

            if (player->GetPosition().y >= 282.0f && abutre->IsActive() && CheckCollisionRecs(player->GetBounds(), abutre->GetBounds())) {
                if (!player->IsInvulnerable()) PlaySound(sndLionHurt);
                player->TakeDamage(1);
            }

            const auto& lasers = abutre->GetLasers();
            for (size_t i = 0; i < lasers.size(); i++) {
                Rectangle laserRec = { lasers[i].pos.x, lasers[i].pos.y, 16.0f, 5.0f };
                if (CheckCollisionRecs(player->GetBounds(), laserRec)) {
                    if (!player->IsInvulnerable()) PlaySound(sndLionHurt);
                    player->TakeDamage(1);
                    abutre->ClearLaser(i);
                    break;
                }
            }
        }

        if (!abutre->IsActive() && !abutreDefeated) {
            abutreDefeated = true;
            player->ForceIdle(); // Destrava a pose de soco do Lion-O!
            step = IntroStep::CLAW_UNLOCKED;
            clawItem = new Item({ player->GetPosition().x + 220.0f, 335.0f }, ItemType::CLAW_SHIELD, "assets/item_claw.png");
            dialogue.StartDialogue({
                { "JAGA", "Vitoria limpa! Os tres mutantes foram derrotados com honra!" },
                { "JAGA", "Veja adiante: o lendario Escudo Garra sobreviveu a queda! Va busca-lo!" }
            });
        }
    }

    // ---- COLETA DO ESCUDO GARRA ----
    if (clawItem && !clawItem->IsCollected()) {
        clawItem->Update(dt);
        if (CheckCollisionRecs(player->GetBounds(), clawItem->GetBounds())) {
            clawItem->Collect();
            PlaySound(sndSwordPickup);
            player->ForceIdle();
            player->SetWeaponState(WeaponState::CLAW_SHIELD);
            step = IntroStep::TUTORIAL_CLAW_SHOOT;
            dialogue.StartDialogue({
                { "JAGA", "O Escudo Garra esta equipado em seu braco!" },
                { "JAGA", "A garra tem longo alcance e puxa o inimigo para perto de voce." },
                { "JAGA", "Feche este aviso com [ENTER] e aperte [K] para testar o disparo!" }
            });
        }
    }

    // ---- COMBATE CONTRA O BROCA (CHEFE DIFÍCIL!) ----
    if (step == IntroStep::DRILLER_BATTLE && driller) {
        if (driller->IsActive()) {
            if (IsKeyPressed(KEY_K) && player->CanUseClaw() && !player->IsClawShooting()) {
                PlaySound(sndClawShoot);
            }

            driller->UpdateCombat(dt, player->GetPosition(), false);

            if (player->IsClawShooting() && !driller->IsDying()) {
                if (CheckCollisionRecs(player->GetClawHitbox(), driller->GetBounds())) {
                    PlaySound(sndClawHit);
                    driller->PullToFrontOfPlayer(player->GetPosition(), player->GetSize(), player->IsFacingRight());
                    player->RetractClaw();
                }
            }

            if (player->IsAttacking() && !driller->IsDying()) {
                if (CheckCollisionRecs(player->GetAttackHitbox(), driller->GetBounds())) {
                    PlaySound(sndPunch);
                    // Causa 1 de dano por golpe na blindagem pesada do Broca!
                    driller->TakeDamage(1);
                    if (!driller->IsActive()) PlaySound(sndDrillerDeath);
                }
            }

            if (player->GetPosition().y >= 280.0f && !driller->IsDying() && !driller->IsStunned()) {
                if (CheckCollisionRecs(player->GetBounds(), driller->GetBounds())) {
                    if (!player->IsInvulnerable()) {
                        PlaySound(sndLionHurt);
                        TriggerShake(0.25f, 6.0f);
                    }
                    // No Modo Fúria, a broca arranca 2 de vida por atropelamento!
                    player->TakeDamage(driller->IsEnraged() ? 2 : 1);
                }
            }
        }

        if (!driller->IsActive() && !drillerDefeated) {
            drillerDefeated = true;
            player->ForceIdle();
            swordItem = new Item({ driller->GetPosition().x, 325.0f }, ItemType::SWORD_OF_OMENS, "assets/item_sword.png");
            TriggerShake(0.8f, 5.0f);
            dialogue.StartDialogue({
                { "JAGA", "O monstro cibernetico finalmente ruiu!" },
                { "JAGA", "O Olho de Thundera brilha. Tome a Espada Justiceira!" }
            });
        }
    }

    // ---- TESTE LIVRE DA ESPADA ----
    if (swordItem && !swordItem->IsCollected()) {
        swordItem->Update(dt);
        if (CheckCollisionRecs(player->GetBounds(), swordItem->GetBounds())) {
            swordItem->Collect();
            PlaySound(sndSwordPickup);
            player->ForceIdle();
            player->SetWeaponState(WeaponState::AWAKENED_SWORD);
            step = IntroStep::SWORD_TESTING;
            swordTestTimer = 12.0f;
            dialogue.StartDialogue({
                { "JAGA", "THUNDERCATS, HOOO! A espada desperta em sua plenitude!" },
                { "JAGA", "Aproveite para golpear com [J] e sentir seu poder supremo!" }
            });
        }
    }

    if (step == IntroStep::SWORD_TESTING) {
        swordTestTimer -= dt;
        if (IsKeyPressed(KEY_J)) {
            PlaySound(sndClawHit);
        }
        if (swordTestTimer <= 0.0f) {
            step = IntroStep::STAGE_FINISHED;
            state = GameState::STAGE_CLEAR;
        }
    }
}

void Game::Draw() {
    BeginTextureMode(target);
    ClearBackground(BLACK);

    BeginMode2D(camera);

    if (texBackground.id > 0) {
        Rectangle srcRec = { 0.0f, 0.0f, (float)texBackground.width, (float)texBackground.height };
        for (int i = 0; i < 7; i++) {
            DrawTexturePro(texBackground, srcRec, { (float)virtualWidth * i, 0.0f, (float)virtualWidth, (float)virtualHeight }, { 0, 0 }, 0.0f, WHITE);
        }
    } else {
        DrawRectangle(0, 0, (int)worldWidth, virtualHeight, Color{ 22, 16, 32, 255 });
    }

    if (clawItem) clawItem->Draw();
    if (swordItem) swordItem->Draw();

    if (simiano && simiano->IsActive()) simiano->Draw();
    if (chacal && chacal->IsActive()) chacal->Draw();
    if (abutre && abutre->IsActive()) abutre->Draw();

    if (driller && driller->IsActive()) driller->Draw();
    if (step != IntroStep::CANYON_SHOWCASE) player->Draw();

    EndMode2D();

    if (step == IntroStep::CANYON_SHOWCASE && timer < 2.0f) {
        float fade = 1.0f - (timer / 2.0f);
        DrawRectangle(0, 0, virtualWidth, virtualHeight, Fade(BLACK, fade));
        DrawTextOutlined("PROLOGO: O DESPERTAR NO TERCEIRO MUNDO", 150, 190, 24, Fade(GOLD, fade), Fade(BLACK, fade));
    }

    DrawTextOutlined("LION-O", 20, 16, 20, GOLD, BLACK);
    DrawRectangle(20, 38, 180, 14, RED);
    DrawRectangle(20, 38, (int)(180.0f * ((float)player->GetHealth() / player->GetMaxHealth())), 14, GREEN);

    if (step == IntroStep::TUTORIAL_CLAW_SHOOT) {
        DrawTextOutlined(">>> PRESSIONE [K] AGORA PARA DISPARAR A GARRA! <<<", 20, 58, 16, SKYBLUE, BLACK);
    } else if (step == IntroStep::WAITING_CLAW_TIMER) {
        DrawTextOutlined(TextFormat("RECARREGANDO GARRA PARA O CHEFE: %.1fs", clawTimer), 20, 58, 15, ORANGE, BLACK);
        DrawRectangle(20, 78, 180, 8, DARKGRAY);
        float cdRatio = 1.0f - (clawTimer / 8.0f);
        DrawRectangle(20, 78, (int)(180.0f * cdRatio), 8, GOLD);
    } else if (step == IntroStep::DRILLER_BATTLE) {
        DrawTextOutlined("CHEFE O BROCA! SALTE COM [W] E PUXE COM [K]!", 20, 58, 16, ORANGE, BLACK);
        if (player->GetClawCooldown() > 0.0f) {
            DrawRectangle(20, 78, 120, 6, DARKGRAY);
            float cdRatio = 1.0f - (player->GetClawCooldown() / 8.0f);
            DrawRectangle(20, 78, (int)(120.0f * cdRatio), 6, GOLD);
        } else {
            DrawTextOutlined("GARRA PRONTA [K]!", 20, 76, 13, GREEN, BLACK);
        }
    } else if (player->GetWeaponState() == WeaponState::UNARMED) {
        if (step == IntroStep::TUTORIAL_MOVE) {
            DrawTextOutlined("[TUTORIAL] Pressione [A] e [D] para andar!", 20, 58, 16, YELLOW, BLACK);
        } else if (step == IntroStep::TUTORIAL_JUMP) {
            DrawTextOutlined("[TUTORIAL] Pressione [W] ou [ESPACO] para pular!", 20, 58, 16, YELLOW, BLACK);
        } else if (step == IntroStep::TUTORIAL_ATTACK) {
            DrawTextOutlined("[TUTORIAL] Pressione [J] para atacar com os punhos!", 20, 58, 16, YELLOW, BLACK);
        } else if (step == IntroStep::FIGHTING_SIMIANO) {
            DrawTextOutlined("DUELO 1: DERROTE O SIMIANO COM [J]!", 20, 58, 16, RED, BLACK);
        } else if (step == IntroStep::FIGHTING_CHACAL) {
            DrawTextOutlined("DUELO 2: DERROTE O CHACAL! SALTE COM [W] OU [ESPACO]!", 20, 58, 16, ORANGE, BLACK);
        } else if (step == IntroStep::FIGHTING_ABUTRE) {
            DrawTextOutlined("DUELO 3: DERROTE O ABUTRE! DESVIE DOS LASERS!", 20, 58, 16, SKYBLUE, BLACK);
        } else if (step == IntroStep::CLAW_UNLOCKED) {
            DrawTextOutlined("AVANCE E PEGUE O ESCUDO GARRA NO CHAO!", 20, 58, 16, GOLD, BLACK);
        }
    } else if (step == IntroStep::SWORD_TESTING) {
        DrawTextOutlined(TextFormat("ESPADA JUSTICEIRA ATIVA! TESTE O PODER: %.1fs", swordTestTimer), 20, 58, 16, GOLD, BLACK);
        DrawRectangle(20, 78, (int)(180.0f * (swordTestTimer / 12.0f)), 8, GOLD);
    }

    if (state == GameState::STAGE_CLEAR) {
        DrawRectangle(0, 0, virtualWidth, virtualHeight, Fade(BLACK, 0.75f));
        DrawTextOutlined("PRIMEIRA FASE CONCLUIDA COM HONRA!", 160, 160, 28, GOLD, BLACK);
        DrawTextOutlined("Lion-O dominou a Espada Justiceira e expulsou as ameacas!", 100, 210, 20, RAYWHITE, BLACK);
        DrawTextOutlined("Pressione [ENTER] ou [R] para reiniciar o Prologo", 220, 270, 16, LIGHTGRAY, BLACK);
    } else if (state == GameState::GAME_OVER) {
        DrawRectangle(0, 0, virtualWidth, virtualHeight, Fade(BLACK, 0.80f));
        DrawTextOutlined("LION-O FOI DERROTADO!", 240, 170, 30, RED, BLACK);
        DrawTextOutlined("O Terceiro Mundo caiu nas maos dos Mutantes...", 180, 215, 18, RAYWHITE, BLACK);
        DrawTextOutlined("Pressione [ENTER] ou [R] para tentar novamente", 215, 270, 16, GOLD, BLACK);
    }

    dialogue.Draw();

    EndTextureMode();

    BeginDrawing();
    ClearBackground(BLACK);

    Rectangle sourceRec = { 0.0f, 0.0f, (float)target.texture.width, -(float)target.texture.height };
    Rectangle destRec = {
        renderRecOrigin.x,
        renderRecOrigin.y,
        (float)virtualWidth * renderScale,
        (float)virtualHeight * renderScale
    };
    DrawTexturePro(target.texture, sourceRec, destRec, { 0.0f, 0.0f }, 0.0f, WHITE);

    EndDrawing();
}