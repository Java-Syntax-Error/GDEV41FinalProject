#pragma once
#include <raylib.h>
#include <unordered_map>
#include <vector>
#include <cmath>
#include "entt.hpp"
#include "components.hpp"
#include "systems.hpp"
#include "resources.hpp"

enum SceneID {
    SCENE_TITLE = 0,
    SCENE_DIFFICULTY = 1,
    SCENE_GAMEPLAY = 2
};

struct GameConfig {
    int amountOfFuses = 3;
    float fuseDuration = 45.0f;
    float openDuration = 3.0f;
};

class Scene {
public:
    virtual ~Scene() = default;
    virtual void Begin() = 0;
    virtual void End() = 0;
    virtual void Update(float dt) = 0;
    virtual void Draw() = 0;
};

class SceneManager {
private:
    std::unordered_map<int, Scene*> m_scenes;
    Scene* activeScene = nullptr;
    int activeSceneId = -1;

public:
    void RegisterScene(Scene* scene, int id) {
        m_scenes[id] = scene;
    }

    void UnregisterScene(int id) {
        if (activeSceneId == id) {
            if (activeScene != nullptr) {
                activeScene->End();
            }
            activeScene = nullptr;
            activeSceneId = -1;
        }
        m_scenes.erase(id);
    }

    void SwitchScene(int sceneId) {
        auto it = m_scenes.find(sceneId);
        if (it == m_scenes.end()) return;

        if (activeScene != nullptr) {
            activeScene->End();
        }
        activeSceneId = sceneId;
        activeScene = it->second;
        if (activeScene != nullptr) {
            activeScene->Begin();
        }
    }

    Scene* GetActiveScene() {
        return activeScene;
    }
};

class TitleScene : public Scene {
private:
    SceneManager& sceneManager;
    int windowSize;
    Texture2D logoTex = { 0 };

public:
    TitleScene(SceneManager& manager, int winSize)
        : sceneManager(manager), windowSize(winSize) {}

    void Begin() override {
        Music& bgm = ResourceManager::GetMusic("assets/audio/theme.mp3", true);
        StopMusicStream(bgm);
        PlayMusicStream(bgm);

        if (FileExists("assets/images/logo.png")) {
            logoTex = ResourceManager::GetTexture("assets/images/logo.png");
        }
    }

    void End() override {}

    void Update(float dt) override {
        Music& bgm = ResourceManager::GetMusic("assets/audio/theme.mp3", true);
        UpdateMusicStream(bgm);

        Vector2 mouse = GetMousePosition();
        Rectangle playBtn = { windowSize / 2.0f - 130.0f, 540.0f, 260.0f, 75.0f };
        if (CheckCollisionPointRec(mouse, playBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            sceneManager.SwitchScene(SCENE_DIFFICULTY);
        }
    }

    void Draw() override {
        Vector2 mouse = GetMousePosition();
        Rectangle playBtn = { windowSize / 2.0f - 130.0f, 540.0f, 260.0f, 75.0f };
        bool hoverPlay = CheckCollisionPointRec(mouse, playBtn);

        ClearBackground({ 15, 18, 26, 255 });

        Rectangle logoBox = { windowSize / 2.0f - 220.0f, 90.0f, 440.0f, 340.0f };
        if (logoTex.id > 0) {
            float scale = fminf(logoBox.width / logoTex.width, logoBox.height / logoTex.height);
            float drawW = logoTex.width * scale;
            float drawH = logoTex.height * scale;
            DrawTexturePro(
                logoTex,
                { 0, 0, (float)logoTex.width, (float)logoTex.height },
                { logoBox.x + (logoBox.width - drawW) / 2.0f, logoBox.y + (logoBox.height - drawH) / 2.0f, drawW, drawH },
                { 0, 0 }, 0.0f, WHITE
            );
        } else {
            DrawRectangleRec(logoBox, { 28, 33, 46, 255 });
            DrawRectangleLinesEx(logoBox, 3.0f, GOLD);
            const char* title1 = "BLACKOUT";
            const char* title2 = "BUNGALOW";
            DrawText(title1, (windowSize - MeasureText(title1, 56)) / 2, 185, 56, GOLD);
            DrawText(title2, (windowSize - MeasureText(title2, 48)) / 2, 255, 48, RAYWHITE);
        }

        DrawRectangleRec(playBtn, hoverPlay ? GOLD : RAYWHITE);
        DrawRectangleLinesEx(playBtn, 3.0f, BLACK);
        const char* playTxt = "PLAY";
        DrawText(playTxt, (int)(playBtn.x + (playBtn.width - MeasureText(playTxt, 36)) / 2), (int)(playBtn.y + 20), 36, BLACK);
    }
};

class DifficultyScene : public Scene {
private:
    SceneManager& sceneManager;
    GameConfig& config;
    int windowSize;

public:
    DifficultyScene(SceneManager& manager, GameConfig& cfg, int winSize)
        : sceneManager(manager), config(cfg), windowSize(winSize) {}

    void Begin() override {
        Music& bgm = ResourceManager::GetMusic("assets/audio/theme.mp3", true);
        StopMusicStream(bgm);
        PlayMusicStream(bgm);
    }

    void End() override {}

    void Update(float dt) override {
        Music& bgm = ResourceManager::GetMusic("assets/audio/theme.mp3", true);
        UpdateMusicStream(bgm);

        Vector2 mouse = GetMousePosition();
        if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;

        Rectangle easyBtn = { windowSize / 2.0f - 160.0f, 250.0f, 320.0f, 75.0f };
        Rectangle normalBtn = { windowSize / 2.0f - 160.0f, 360.0f, 320.0f, 75.0f };
        Rectangle hardBtn = { windowSize / 2.0f - 160.0f, 470.0f, 320.0f, 75.0f };

        if (CheckCollisionPointRec(mouse, easyBtn)) {
            config = { 3, 45.0f, 3.0f };
            sceneManager.SwitchScene(SCENE_GAMEPLAY);
        } else if (CheckCollisionPointRec(mouse, normalBtn)) {
            config = { 5, 75.0f, 3.0f };
            sceneManager.SwitchScene(SCENE_GAMEPLAY);
        } else if (CheckCollisionPointRec(mouse, hardBtn)) {
            config = { 10, 135.0f, 2.5f };
            sceneManager.SwitchScene(SCENE_GAMEPLAY);
        }
    }

    void Draw() override {
        Vector2 mouse = GetMousePosition();
        Rectangle easyBtn = { windowSize / 2.0f - 160.0f, 250.0f, 320.0f, 75.0f };
        Rectangle normalBtn = { windowSize / 2.0f - 160.0f, 360.0f, 320.0f, 75.0f };
        Rectangle hardBtn = { windowSize / 2.0f - 160.0f, 470.0f, 320.0f, 75.0f };

        bool hoverEasy = CheckCollisionPointRec(mouse, easyBtn);
        bool hoverNormal = CheckCollisionPointRec(mouse, normalBtn);
        bool hoverHard = CheckCollisionPointRec(mouse, hardBtn);

        ClearBackground({ 15, 18, 26, 255 });

        const char* header = "SELECT DIFFICULTY";
        DrawText(header, (windowSize - MeasureText(header, 42)) / 2, 130, 42, GOLD);

        DrawRectangleRec(easyBtn, hoverEasy ? GREEN : DARKGREEN);
        DrawRectangleLinesEx(easyBtn, 3.0f, WHITE);
        const char* easyTxt = "EASY (3 Fuses)";
        DrawText(easyTxt, (int)(easyBtn.x + (easyBtn.width - MeasureText(easyTxt, 26)) / 2), (int)(easyBtn.y + 24), 26, WHITE);

        DrawRectangleRec(normalBtn, hoverNormal ? ORANGE : BROWN);
        DrawRectangleLinesEx(normalBtn, 3.0f, WHITE);
        const char* normTxt = "NORMAL (5 Fuses)";
        DrawText(normTxt, (int)(normalBtn.x + (normalBtn.width - MeasureText(normTxt, 26)) / 2), (int)(normalBtn.y + 24), 26, WHITE);

        DrawRectangleRec(hardBtn, hoverHard ? RED : MAROON);
        DrawRectangleLinesEx(hardBtn, 3.0f, WHITE);
        const char* hardTxt = "HARD (10 Fuses)";
        DrawText(hardTxt, (int)(hardBtn.x + (hardBtn.width - MeasureText(hardTxt, 26)) / 2), (int)(hardBtn.y + 24), 26, WHITE);
    }
};

class GameplayScene : public Scene {
private:
    SceneManager& sceneManager;
    GameConfig& config;
    int windowSize;
    int mapW;
    int mapH;

    entt::registry registry;
    entt::entity player = entt::null;
    Camera2D camera = { 0 };

    Image mapImg = { 0 };
    std::vector<Rectangle> walls;
    Texture2D mapTex = { 0 };
    Texture2D technicianTex = { 0 };
    Texture2D fuseTex = { 0 };
    Texture2D darknessTex = { 0 };

    bool isWinPhase = false;
    float winExploreTimer = 0.0f;

public:
    GameplayScene(SceneManager& manager, GameConfig& cfg, int winSize, int w, int h)
        : sceneManager(manager), config(cfg), windowSize(winSize), mapW(w), mapH(h) {
        mapImg = LoadImage("assets/images/map1.png");
        ImageResize(&mapImg, mapW, mapH);
        walls = ExtractWhiteWalls(mapImg, 4);
        mapTex = ResourceManager::RegisterTexture("map1_resized", LoadTextureFromImage(mapImg));

        technicianTex = ResourceManager::GetTexture("assets/images/technicianspritesheet.png", true);

        Image fuseImg = LoadImage("assets/images/fuseboxspritesheet.png");
        Rectangle fuseBounds = GetImageAlphaBorder(fuseImg, 0.1f);
        ImageCrop(&fuseImg, { 0.0f, fuseBounds.y, (float)fuseImg.width, fuseBounds.height });
        Texture2D croppedFuse = LoadTextureFromImage(fuseImg);
        SetTextureFilter(croppedFuse, TEXTURE_FILTER_POINT);
        fuseTex = ResourceManager::RegisterTexture("fusebox_cropped", croppedFuse);
        UnloadImage(fuseImg);

        darknessTex = ResourceManager::RegisterTexture("darkness_mask", CreateLightEffect(windowSize, 110.0f, 190.0f));
    }

    ~GameplayScene() override {
        if (mapImg.data != nullptr) {
            UnloadImage(mapImg);
        }
    }

    void Begin() override {
        Music& bgm = ResourceManager::GetMusic("assets/audio/theme.mp3", true);
        StopMusicStream(bgm);
        PlayMusicStream(bgm);

        isWinPhase = false;
        winExploreTimer = 0.0f;
        registry.clear();

        player = registry.create();
        registry.emplace<PlayerTag>(player);
        registry.emplace<PositionComponent>(player, Vector2{ mapW / 2.0f, mapH / 2.0f });
        registry.emplace<VelocityComponent>(player, Vector2{ 0.0f, 0.0f }, 230.0f);
        registry.emplace<ColliderComponent>(player, 26.0f, 26.0f);
        registry.emplace<SpriteComponent>(player, technicianTex, 3, 4);

        camera.offset = { windowSize / 2.0f, windowSize / 2.0f };
        camera.target = { mapW / 2.0f, mapH / 2.0f };
        camera.zoom = 1.0f;

        SpawnRandomFuses(registry, walls, mapImg, fuseTex, config.amountOfFuses, config.fuseDuration, config.openDuration);
    }

    void End() override {
        registry.clear();
    }

    void Update(float dt) override {
        Music& bgm = ResourceManager::GetMusic("assets/audio/theme.mp3", true);
        UpdateMusicStream(bgm);

        bool inMinigame = !isWinPhase && !registry.view<ActiveTaskTag>().empty();

        if (!inMinigame) {
            PlayerInputSystem(registry);
            MovementCollisionSystem(registry, walls, dt);
            SpriteAnimationSystem(registry, dt);
        } else {
            for (auto e : registry.view<PlayerTag, VelocityComponent>()) {
                registry.get<VelocityComponent>(e).velocity = { 0.0f, 0.0f };
            }
            SpriteAnimationSystem(registry, dt);
        }

        Vector2 currentPos = registry.get<PositionComponent>(player).position;
        FuseSystem(registry, currentPos, dt, isWinPhase);

        if (!isWinPhase) {
            TaskUpdateSystem(registry, dt);

            if (AreAllFusesFixed(registry)) {
                auto activeTasks = registry.view<ActiveTaskTag>();
                registry.remove<ActiveTaskTag>(activeTasks.begin(), activeTasks.end());

                isWinPhase = true;
                winExploreTimer = 5.0f;
                StopMusicStream(bgm);
                PlayMusicStream(bgm);
            }
        } else {
            winExploreTimer -= dt;
            if (winExploreTimer <= 0.0f) {
                sceneManager.SwitchScene(SCENE_TITLE);
                return;
            }
        }

        camera.target = currentPos;
    }

    void Draw() override {
        Vector2 currentPos = registry.get<PositionComponent>(player).position;

        ClearBackground(BLACK);

        BeginMode2D(camera);
            DrawTextureEx(mapTex, { 0.0f, 0.0f }, 0.0f, 1947.0f / (float)mapTex.width, WHITE);
            FuseRenderSystem(registry, currentPos);
            SpriteRenderSystem(registry);
        EndMode2D();

        if (!isWinPhase) {
            DrawTexture(darknessTex, 0, 0, WHITE);
            FuseTimerHUDSystem(registry);
            TaskRenderSystem(registry);
        } else {
            const char* banner = "POWER RESTORED! Explore the Bungalow...";
            DrawRectangle(0, 0, windowSize, 44, Fade(BLACK, 0.65f));
            DrawText(banner, (windowSize - MeasureText(banner, 22)) / 2, 11, 22, GOLD);

            if (winExploreTimer <= 2.0f) {
                DrawRectangle(180, 320, 440, 140, Fade(BLACK, 0.85f));
                DrawRectangleLinesEx({ 180, 320, 440, 140 }, 4.0f, GOLD);
                const char* winTxt = "YOU WIN!";
                DrawText(winTxt, (windowSize - MeasureText(winTxt, 64)) / 2, 358, 64, GREEN);
            }
        }
    }
};