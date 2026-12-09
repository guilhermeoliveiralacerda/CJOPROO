#include "DialogueManager.h"
#include <algorithm>
#include <sstream>

DialogueManager::DialogueManager()
    : currentLineIndex(0),
      isActive(false),
      fontLoaded(false),
      texJaga({ 0 }),
      textProgress(0.0f),
      textSpeed(45.0f),
      isLineFinished(false) {}

DialogueManager::~DialogueManager() {
    if (fontLoaded) {
        UnloadFont(arcadeFont);
    }
    if (texJaga.id > 0) {
        UnloadTexture(texJaga);
    }
}

void DialogueManager::Init() {
    if (FileExists("assets/font_arcade.ttf")) {
        arcadeFont = LoadFontEx("assets/font_arcade.ttf", 22, nullptr, 0);
        SetTextureFilter(arcadeFont.texture, TEXTURE_FILTER_POINT);
        fontLoaded = true;
    }

    if (FileExists("assets/jaga_bust.png")) {
        texJaga = LoadTexture("assets/jaga_bust.png");
        SetTextureFilter(texJaga, TEXTURE_FILTER_POINT);
    }
}

void DialogueManager::StartDialogue(const std::vector<DialogueLine>& lines) {
    dialogueQueue = lines;
    currentLineIndex = 0;
    textProgress = 0.0f;
    isLineFinished = false;
    isActive = !dialogueQueue.empty();
}

void DialogueManager::Update(float dt) {
    if (!isActive || dialogueQueue.empty() || currentLineIndex >= dialogueQueue.size()) {
        isActive = false;
        return;
    }

    const std::string& fullText = dialogueQueue[currentLineIndex].text;

    if (!isLineFinished) {
        textProgress += textSpeed * dt;
        if (textProgress >= (float)fullText.length()) {
            textProgress = (float)fullText.length();
            isLineFinished = true;
        }
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
        if (!isLineFinished) {
            textProgress = (float)fullText.length();
            isLineFinished = true;
        } else {
            currentLineIndex++;
            textProgress = 0.0f;
            isLineFinished = false;

            if (currentLineIndex >= dialogueQueue.size()) {
                isActive = false;
            }
        }
    }
}

void DialogueManager::DrawWrappedText(const std::string& text, float posX, float posY, float maxWidth, float fontSize, Color color) {
    std::istringstream words(text);
    std::string word;
    std::string currentLine = "";
    float curY = posY;
    float lineHeight = fontSize + 6.0f;

    while (words >> word) {
        std::string testLine = currentLine.empty() ? word : (currentLine + " " + word);
        float lineW = fontLoaded ? MeasureTextEx(arcadeFont, testLine.c_str(), fontSize, 1.0f).x
                                 : (float)MeasureText(testLine.c_str(), (int)fontSize);

        if (lineW > maxWidth && !currentLine.empty()) {
            if (fontLoaded) {
                DrawTextEx(arcadeFont, currentLine.c_str(), { posX, curY }, fontSize, 1.0f, color);
            } else {
                DrawText(currentLine.c_str(), (int)posX, (int)curY, (int)fontSize, color);
            }
            currentLine = word;
            curY += lineHeight;
        } else {
            currentLine = testLine;
        }
    }

    if (!currentLine.empty()) {
        if (fontLoaded) {
            DrawTextEx(arcadeFont, currentLine.c_str(), { posX, curY }, fontSize, 1.0f, color);
        } else {
            DrawText(currentLine.c_str(), (int)posX, (int)curY, (int)fontSize, color);
        }
    }
}

void DialogueManager::Draw() {
    if (!isActive || dialogueQueue.empty() || currentLineIndex >= dialogueQueue.size()) return;

    const DialogueLine& current = dialogueQueue[currentLineIndex];

    // Caixa de diálogo com folga para a direita
    DrawRectangle(140, 315, 635, 115, Color{ 8, 8, 16, 235 });
    DrawRectangleLines(140, 315, 635, 115, GOLD);

    // Avatar do Jaga solto e grande
    if (texJaga.id > 0) {
        float jagaH = 145.0f;
        float jagaW = ((float)texJaga.width / (float)texJaga.height) * jagaH;
        Rectangle src = { 0.0f, 0.0f, (float)texJaga.width, (float)texJaga.height };
        Rectangle dest = { 15.0f, 290.0f, jagaW, jagaH };
        DrawTexturePro(texJaga, src, dest, { 0.0f, 0.0f }, 0.0f, Fade(WHITE, 0.95f));
    } else {
        DrawText("JAGA", 45, 360, 20, GOLD);
    }

    if (fontLoaded) {
        DrawTextEx(arcadeFont, current.speaker.c_str(), { 160.0f, 325.0f }, 17.0f, 1.0f, GOLD);
    } else {
        DrawText(current.speaker.c_str(), 160, 325, 17, GOLD);
    }

    int charCount = (int)textProgress;
    std::string visibleText = current.text.substr(0, charCount);
    DrawWrappedText(visibleText, 160.0f, 350.0f, 580.0f, fontLoaded ? 14.0f : 15.0f, RAYWHITE);

    // Posicionamento seguro para nunca cortar na borda direita
    const char* hint = isLineFinished ? "[ENTER] Proximo..." : "[ENTER] Pular";
    Color hintCol = isLineFinished ? YELLOW : LIGHTGRAY;
    if (fontLoaded) {
        DrawTextEx(arcadeFont, hint, { 590.0f, 404.0f }, 11.0f, 1.0f, hintCol);
    } else {
        DrawText(hint, 600, 404, 11, hintCol);
    }
}