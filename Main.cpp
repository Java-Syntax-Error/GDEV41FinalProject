#include <raylib.h>
#include <iostream>

int main() {
    
    const int WINDOW_WIDTH = 1200;
    const int WINDOW_HEIGHT = 800;
    SetTargetFPS(60);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "C++");
    InitAudioDevice();

    Rectangle button = {50, 550, 200, 75};
    Color buttonColor = WHITE;
    Color backgroundColor = BLACK;
    // INEFFICIENT TASK VARIABLES BUT FOR TESTING LANG
    Rectangle task1 = {600, 300, 75, 75};    
    Rectangle task2 = {700, 300, 75, 75};
    Rectangle task3 = {800, 300, 75, 75};
    Rectangle task4 = {600, 400, 75, 75};
    Rectangle task5 = {700, 400, 75, 75};
    Rectangle task6 = {800, 400, 75, 75};
    Color taskColor = GRAY;    
    Texture logo = LoadTexture("CPP_Logo.png");
    Music music = LoadMusicStream("Menu_Theme.mp3");
    bool start = false;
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
            DrawRectangleRec(task1, taskColor);
            DrawRectangleRec(task2, taskColor);
            DrawRectangleRec(task3, taskColor);
            DrawRectangleRec(task4, taskColor);
            DrawRectangleRec(task5, taskColor);
            DrawRectangleRec(task6, taskColor);

        }
        EndDrawing();
        std::cout << "\n\n" << GetFPS() << "FPS\n\n";
    }
    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}