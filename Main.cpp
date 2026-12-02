#include <raylib.h>
#include "entt.hpp"
#include "components.hpp"
#include "systems.hpp"
#include <raymath.h>
#include <vector>

enum class GameScreen {
    ENTRY_TITLE,
    ENTRY_DIFFICULTY,
    GAMEPLAY,
    WIN_EXPLORE
};

int main() {
    const int WINDOW_SIZE = 800;
    const int MAP_W = 1947;
    const int MAP_H = 2200;

    InitWindow(WINDOW_SIZE, WINDOW_SIZE, "Blackout Bungalow");
    SetExitKey(KEY_NULL);
    InitAudioDevice();
    SetTargetFPS(60);

    Music bgm = LoadMusicStream("assets/audio/theme.mp3");
    bgm.looping = true;
    PlayMusicStream(bgm);

    auto restartAudioForNewPage = [&]() {
        StopMusicStream(bgm);
        PlayMusicStream(bgm);
    };

    Texture2D logoTex = { 0 };
    if (FileExists("assets/images/logo.png")) {
        logoTex = LoadTexture("assets/images/logo.png");
    }

    Image mapImg = LoadImage("assets/images/map1.png");
    ImageResize(&mapImg, MAP_W, MAP_H);
    std::vector<Rectangle> walls = ExtractWhiteWalls(mapImg, 4);
    Texture2D map = LoadTextureFromImage(mapImg);

    Texture2D technician = LoadTexture("assets/images/technicianspritesheet.png");
    SetTextureFilter(technician, TEXTURE_FILTER_POINT);

    Image fuseImg = LoadImage("assets/images/fuseboxspritesheet.png");
    Rectangle fuseBounds = GetImageAlphaBorder(fuseImg, 0.1f);
    ImageCrop(&fuseImg, { 0.0f, fuseBounds.y, (float)fuseImg.width, fuseBounds.height });
    Texture2D fuseTexture = LoadTextureFromImage(fuseImg);
    SetTextureFilter(fuseTexture, TEXTURE_FILTER_POINT);
    UnloadImage(fuseImg);

    Texture2D darknessTex = CreateLightEffect(WINDOW_SIZE, 110.0f, 190.0f);

    entt::registry registry;
    entt::entity player = entt::null;
    int amountOfFuses = 3;
    float winExploreTimer = 0.0f;

    Camera2D camera = { 0 };
    camera.offset = { WINDOW_SIZE / 2.0f, WINDOW_SIZE / 2.0f };
    camera.zoom = 1.0f;

    auto startNewRun = [&](int fuseCount, float fuseDuration, float openDuration) {
        amountOfFuses = fuseCount;
        registry.clear();

        player = registry.create();
        registry.emplace<PlayerTag>(player);
        registry.emplace<PositionComponent>(player, Vector2{ MAP_W / 2.0f, MAP_H / 2.0f });
        registry.emplace<VelocityComponent>(player, Vector2{ 0.0f, 0.0f }, 230.0f);
        registry.emplace<ColliderComponent>(player, 26.0f, 26.0f);
        registry.emplace<SpriteComponent>(player, technician, 3, 4);

        camera.target = { MAP_W / 2.0f, MAP_H / 2.0f };
        SpawnRandomFuses(registry, walls, mapImg, fuseTexture, amountOfFuses, fuseDuration, openDuration);
    };

    GameScreen currentScreen = GameScreen::ENTRY_TITLE;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        UpdateMusicStream(bgm);

        Vector2 mouse = GetMousePosition();
        bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        if (currentScreen == GameScreen::ENTRY_TITLE) {
            Rectangle playBtn = { WINDOW_SIZE / 2.0f - 130.0f, 540.0f, 260.0f, 75.0f };
            bool hoverPlay = CheckCollisionPointRec(mouse, playBtn);

            if (hoverPlay && clicked) {
                currentScreen = GameScreen::ENTRY_DIFFICULTY;
                restartAudioForNewPage();
            }

            BeginDrawing();
                ClearBackground({ 15, 18, 26, 255 });

                Rectangle logoBox = { WINDOW_SIZE / 2.0f - 220.0f, 90.0f, 440.0f, 340.0f };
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
                    DrawText(title1, (WINDOW_SIZE - MeasureText(title1, 56)) / 2, 185, 56, GOLD);
                    DrawText(title2, (WINDOW_SIZE - MeasureText(title2, 48)) / 2, 255, 48, RAYWHITE);
                }

                DrawRectangleRec(playBtn, hoverPlay ? GOLD : RAYWHITE);
                DrawRectangleLinesEx(playBtn, 3.0f, BLACK);
                const char* playTxt = "PLAY";
                DrawText(playTxt, (int)(playBtn.x + (playBtn.width - MeasureText(playTxt, 36)) / 2), (int)(playBtn.y + 20), 36, BLACK);
            EndDrawing();
        }
        else if (currentScreen == GameScreen::ENTRY_DIFFICULTY) {
            Rectangle easyBtn = { WINDOW_SIZE / 2.0f - 160.0f, 250.0f, 320.0f, 75.0f };
            Rectangle normalBtn = { WINDOW_SIZE / 2.0f - 160.0f, 360.0f, 320.0f, 75.0f };
            Rectangle hardBtn = { WINDOW_SIZE / 2.0f - 160.0f, 470.0f, 320.0f, 75.0f };

            bool hoverEasy = CheckCollisionPointRec(mouse, easyBtn);
            bool hoverNormal = CheckCollisionPointRec(mouse, normalBtn);
            bool hoverHard = CheckCollisionPointRec(mouse, hardBtn);

            if (clicked) {
                if (hoverEasy) {
                    startNewRun(3, 45.0f, 3.0f);
                    currentScreen = GameScreen::GAMEPLAY;
                    restartAudioForNewPage();
                } else if (hoverNormal) {
                    startNewRun(5, 75.0f, 3.0f);
                    currentScreen = GameScreen::GAMEPLAY;
                    restartAudioForNewPage();
                } else if (hoverHard) {
                    startNewRun(10, 135.0f, 2.5f);
                    currentScreen = GameScreen::GAMEPLAY;
                    restartAudioForNewPage();
                }
            }

            BeginDrawing();
                ClearBackground({ 15, 18, 26, 255 });

                const char* header = "SELECT DIFFICULTY";
                DrawText(header, (WINDOW_SIZE - MeasureText(header, 42)) / 2, 130, 42, GOLD);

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
            EndDrawing();
        }
        else if (currentScreen == GameScreen::GAMEPLAY || currentScreen == GameScreen::WIN_EXPLORE) {
            bool isWinPhase = (currentScreen == GameScreen::WIN_EXPLORE);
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

                    winExploreTimer = 5.0f;
                    currentScreen = GameScreen::WIN_EXPLORE;
                    restartAudioForNewPage();
                }
            } else {
                winExploreTimer -= dt;
                if (winExploreTimer <= 0.0f) {
                    currentScreen = GameScreen::ENTRY_TITLE;
                    restartAudioForNewPage();
                }
            }

            camera.target = currentPos;

            BeginDrawing();
                ClearBackground(BLACK);

                BeginMode2D(camera);
                    DrawTextureEx(map, { 0.0f, 0.0f }, 0.0f, 1947.0f / (float)map.width, WHITE);
                    FuseRenderSystem(registry, currentPos);
                    SpriteRenderSystem(registry);
                EndMode2D();

                if (!isWinPhase) {
                    DrawTexture(darknessTex, 0, 0, WHITE);
                    FuseTimerHUDSystem(registry);
                    TaskRenderSystem(registry);
                } else {
                    const char* banner = "POWER RESTORED! Explore the Bungalow...";
                    DrawRectangle(0, 0, WINDOW_SIZE, 44, Fade(BLACK, 0.65f));
                    DrawText(banner, (WINDOW_SIZE - MeasureText(banner, 22)) / 2, 11, 22, GOLD);

                    if (winExploreTimer <= 2.0f) {
                        DrawRectangle(180, 320, 440, 140, Fade(BLACK, 0.85f));
                        DrawRectangleLinesEx({ 180, 320, 440, 140 }, 4.0f, GOLD);
                        const char* winTxt = "YOU WIN!";
                        DrawText(winTxt, (WINDOW_SIZE - MeasureText(winTxt, 64)) / 2, 358, 64, GREEN);
                    }
                }
            EndDrawing();
        }
    }

    UnloadImage(mapImg);
    if (logoTex.id > 0) UnloadTexture(logoTex);
    UnloadTexture(technician);
    UnloadTexture(fuseTexture);
    UnloadTexture(darknessTex);
    UnloadTexture(map);
    UnloadMusicStream(bgm);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}