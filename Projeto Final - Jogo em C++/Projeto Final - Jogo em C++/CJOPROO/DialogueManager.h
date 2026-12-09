#ifndef DIALOGUE_MANAGER_H
#define DIALOGUE_MANAGER_H

#include "raylib.h"
#include <string>
#include <vector>

struct DialogueLine {
    std::string speaker;
    std::string text;
};

class DialogueManager {
private:
    std::vector<DialogueLine> dialogueQueue;
    size_t currentLineIndex;
    bool isActive;

    Font arcadeFont;
    bool fontLoaded;

    Texture2D texJaga;

    float textProgress;
    float textSpeed;
    bool isLineFinished;

    void DrawWrappedText(const std::string& text, float posX, float posY, float maxWidth, float fontSize, Color color);

public:
    DialogueManager();
    ~DialogueManager();

    void Init();
    void StartDialogue(const std::vector<DialogueLine>& lines);
    void Update(float dt);
    void Draw();

    bool IsActive() const { return isActive; }
};

#endif