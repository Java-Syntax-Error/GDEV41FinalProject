#include <raylib.h>
#include <iostream>

int main() {
    
    int WIDTH = 1200;
    int HEIGHT = 800;
    SetTargetFPS(60);
    InitWindow(WIDTH, HEIGHT, "C++");
    InitAudioDevice();
    
    Rectangle button = {50, 550, 200, 75};
    Color backgroundColor = BLACK;
    Color buttonColor = WHITE;
    Texture logo = LoadTexture("CPP_Logo.png");
    Music music = LoadMusicStream("Menu_Theme.mp3");
    bool start = false;
    class Button {
        Rectangle bounds;
        Color color;
    };
    PlayMusicStream(music);
    while(!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(backgroundColor);
        DrawRectangleRec(button, buttonColor);
        if (CheckCollisionPointRec(GetMousePosition(), button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            start = !start;
            std::cout << "Hello World!";
        }
        if (!start) {
            backgroundColor = BLACK;
            if (!CheckCollisionPointRec(GetMousePosition(), button)) {
                buttonColor = WHITE;
            } else {
                buttonColor = GRAY;
            }
            DrawTextureEx(logo, {600, 135}, 0, 0.7, WHITE);
            DrawText("Coding\nin\nC++", 50, 135, 100, WHITE);
            UpdateMusicStream(music);
        } else {
            backgroundColor = BLUE;
            buttonColor = GREEN;
            StopMusicStream(music);
            PlayMusicStream(music);
        }
        EndDrawing();
        std::cout << "\n\n" << GetFPS() << "FPS\n\n";
    }
    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}