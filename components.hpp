#include <raylib.h>
#include <string>
#pragma once

struct PositionComponent {
    Vector2 position;
};

struct VelocityComponent {
    Vector2 velocity = {0.0f, 0.0f};
    float speed = 230.0f;
};

struct ColliderComponent {
    float width;
    float height;
};

struct SpriteComponent {
    Texture2D texture;
    int cols = 3;
    int rows = 4;
    int currentRow = 0;
    int stepIndex = 1;
    float animTimer = 0.0f;
    float animSpeed = 0.14f;
    float renderWidth = 48.0f;
    float renderHeight = 48.0f;
};

struct PlayerTag {};

struct FuseComponent {
    int fuseIndex = 1;
    Texture2D texture;
    bool isOpened = false;
    bool isFixed = false;
    float openProgress = 0.0f;
    float openDuration = 5.0f;
    float remainingTime = 0.0f;
    float maxDuration = 60.0f;
    int faceDirection = 0;
};

struct FuseSpawnCandidate {
    Vector2 position;
    int faceDirection;
};

struct ActiveTaskTag {};

struct SlingshotTaskComponent {
    Vector2 anchor = { 400.0f, 420.0f };
    Vector2 ballPos = { 400.0f, 330.0f };
    Vector2 ballVel = { 0.0f, 0.0f };
    float radius = 40.0f;
    float restLength = 95.0f;
    float k = 100.0f;
    float damping = 1.0f;
    bool dragging = false;
    Rectangle targetZone = { 160.0f, 160.0f, 110.0f, 110.0f };
};

struct ChargeTaskComponent {
    int charge = 0;
    int maxCharge = 60000;
};

struct ToggleTaskComponent {
    bool b1 = false;
    bool b2 = false;
    bool b3 = false;
};

struct DiceTaskComponent {
    int value = 1;
    int targetValue = 6;
};

struct TypingTaskComponent {
    std::string targetWord = "KEYBOARD";
    std::string currentInput = "";
};

struct ClickTaskComponent {
    int clicks = 0;
    int targetClicks = 50;
};