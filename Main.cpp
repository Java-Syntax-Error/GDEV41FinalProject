#include <raylib.h>
#include "resources.hpp"
#include "scenes.hpp"

int main() {
    const int WINDOW_SIZE = 800;
    const int MAP_W = 1947;
    const int MAP_H = 2200;

    InitWindow(WINDOW_SIZE, WINDOW_SIZE, "Blackout Bungalow");
    SetExitKey(KEY_NULL);
    InitAudioDevice();
    SetTargetFPS(60);

    SceneManager sceneManager;
    GameConfig config;

    TitleScene titleScene(sceneManager, WINDOW_SIZE);
    DifficultyScene difficultyScene(sceneManager, config, WINDOW_SIZE);
    GameplayScene gameplayScene(sceneManager, config, WINDOW_SIZE, MAP_W, MAP_H);

    sceneManager.RegisterScene(&titleScene, SCENE_TITLE);
    sceneManager.RegisterScene(&difficultyScene, SCENE_DIFFICULTY);
    sceneManager.RegisterScene(&gameplayScene, SCENE_GAMEPLAY);

    sceneManager.SwitchScene(SCENE_TITLE);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        Scene* activeScene = sceneManager.GetActiveScene();

        if (activeScene != nullptr) {
            activeScene->Update(dt);
        }

        BeginDrawing();
            activeScene = sceneManager.GetActiveScene();
            if (activeScene != nullptr) {
                activeScene->Draw();
            }
        EndDrawing();
    }

    ResourceManager::UnloadAll();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}