#include <raylib.h>
#include <raymath.h>
#include <string>
#include <iostream>

const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 800;
const float FPS = 60;
const float TIMESTEP = 1/FPS;
const Vector2 GRAVITY = {0, 1000};

struct Ball {
    Vector2 position;
    float radius;
    Color color;

    float mass;
    float inverse_mass; 
    Vector2 acceleration;
    Vector2 velocity;
};

struct Spring {
    Vector2 spring_start;
    Vector2 spring_end;
    float rest_length;
    float b;
    float k;
};

int main() {

    SetTargetFPS(FPS);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "C++");
    InitAudioDevice();

    Rectangle button = {50, 550, 200, 75};
    Color buttonColor = WHITE;
    Color backgroundColor = BLACK;
    // INEFFICIENT TASK VARIABLES BUT FOR TESTING LANG
    Rectangle task1 = {800, 300, 75, 75};    
    Rectangle task2 = {900, 300, 75, 75};
    Rectangle task3 = {1000, 300, 75, 75};
    Rectangle task4 = {800, 400, 75, 75};
    Rectangle task5 = {900, 400, 75, 75};
    Rectangle task6 = {1000, 400, 75, 75};
    Color taskColor1 = GRAY;
    Color taskColor2 = GRAY;
    Color taskColor3 = GRAY;
    Color taskColor4 = GRAY;
    Color taskColor5 = GRAY;
    Color taskColor6 = GRAY;
    Texture logo = LoadTexture("CPP_Logo.png");
    Music music = LoadMusicStream("Menu_Theme.mp3");
    bool start = false;
    bool motion = false;
    bool bool1 = false;
    bool bool2 = false;
    bool bool3 = false;
    int currentTask = 0;
    int charge = 30000;
    int dice = 1;
    int clicks = 0;
    std::string inputText = "";
    PlayMusicStream(music);

    Ball ball;
    ball.position = {WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 - 90};
    ball.radius = 50;
    ball.color = RED;
    ball.mass = 1.0f;
    ball.inverse_mass = 1 / ball.mass;
    ball.acceleration = Vector2Zero();
    ball.velocity = Vector2Zero();

    Spring spring;
    spring.spring_start = {WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2};
    spring.spring_end = ball.position;
    spring.rest_length = Vector2Distance(spring.spring_start, Vector2Scale(spring.spring_end, 1.1));
    spring.b = 1.0f;
    spring.k = 100.0f;

    float accumulator = 0;
    
    while(!WindowShouldClose()) {
        float delta_time = GetFrameTime();

        Vector2 forces = Vector2Zero();

        Vector2 gravity_force = Vector2Scale(GRAVITY, ball.mass);

        forces = Vector2Add(forces, gravity_force);

        Vector2 spring_force;

        Vector2 D = Vector2Subtract(spring.spring_end, spring.spring_start);
        Vector2 D_norm = Vector2Normalize(D);

        spring_force = Vector2Scale(D_norm, -spring.k * (Vector2Length(D) - spring.rest_length));
        spring_force = Vector2Subtract(spring_force, Vector2Scale(ball.velocity, spring.b));
        forces = Vector2Add(forces, spring_force);

        if(CheckCollisionPointCircle(GetMousePosition(), ball.position, ball.radius)) {
            if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                ball.position = GetMousePosition();
                forces = Vector2Zero();
            }
        }

        ball.acceleration = Vector2Scale(forces, ball.inverse_mass);

        accumulator += delta_time;
        while(accumulator >= TIMESTEP) {
            ball.velocity = Vector2Add(ball.velocity, Vector2Scale(ball.acceleration, TIMESTEP));
            ball.position = Vector2Add(ball.position, Vector2Scale(ball.velocity, TIMESTEP));

            spring.spring_end = ball.position;
            accumulator -= TIMESTEP;
        }

        float spring_thick = 6;

        if(Vector2Length(D) > spring.rest_length) {
            spring_thick -= (Vector2Length(D) / 100);
        }
        else if (Vector2Length(D) < spring.rest_length) {
            spring_thick += (Vector2Length(D) / 100);
        }

        if (ball.position.x <= 125 && ball.position.y <= 125) {
            motion = true;
        }


        BeginDrawing();
        ClearBackground(backgroundColor);
        DrawRectangleRec(button, buttonColor);
        if (CheckCollisionPointRec(GetMousePosition(), button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            start = !start;
            std::cout << "Hello World!";
        }


        if (!start) {
            motion = false;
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
            DrawRectangleRec(task1, taskColor1);
            DrawText("1", task1.x + 30, task1.y + 15, 50, BLACK);
            DrawRectangleRec(task2, taskColor2);
            DrawText("2", task2.x + 30, task2.y + 15, 50, BLACK);
            DrawRectangleRec(task3, taskColor3);
            DrawText("3", task3.x + 30, task3.y + 15, 50, BLACK);
            DrawRectangleRec(task4, taskColor4);
            DrawText("4", task4.x + 30, task4.y + 15, 50, BLACK);
            DrawRectangleRec(task5, taskColor5);
            DrawText("5", task5.x + 30, task5.y + 15, 50, BLACK);
            DrawRectangleRec(task6, taskColor6);
            DrawText("6", task6.x + 30, task6.y + 15, 50, BLACK);

            //1
            if (!motion) {
                if (CheckCollisionPointRec(GetMousePosition(), task1)) {
                    taskColor1 = WHITE;
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        currentTask = 1;
                    }
                } else {
                    taskColor1 = GRAY;
                }
            } else {
                taskColor1 = GREEN;
            }
            //2
            if (charge < 60000) {
                if (CheckCollisionPointRec(GetMousePosition(), task2)) {
                    taskColor2 = WHITE;
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        currentTask = 2;
                    }
                } else {
                    taskColor2 = GRAY;
                }
            } else {
                taskColor2 = GREEN;
            }
            //3
            if (!(bool1 && bool2 && bool3)) {
                if (CheckCollisionPointRec(GetMousePosition(), task3)) {
                    taskColor3 = WHITE;
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        currentTask = 3;
                    }
                } else {
                    taskColor3 = GRAY;
                }
            } else {
                taskColor3 = GREEN;
            }
            //4
            if (dice != 6) {
                if (CheckCollisionPointRec(GetMousePosition(), task4)) {
                    taskColor4 = WHITE;
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        currentTask = 4;
                    }
                } else {
                    taskColor4 = GRAY;
                }
            } else {
                taskColor4 = GREEN;
            }
            //5
            if (inputText != "KEYBOARD") {
                if (CheckCollisionPointRec(GetMousePosition(), task5)) {
                    taskColor5 = WHITE;
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        currentTask = 5;
                    }
                } else {
                    taskColor5 = GRAY;
                }
            } else {
                taskColor5 = GREEN;
            }
            //6
            if (clicks < 50) {
                if (CheckCollisionPointRec(GetMousePosition(), task6)) {
                    taskColor6 = WHITE;
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        currentTask = 6;
                    }
                } else {
                    taskColor6 = GRAY;
                }
            } else {
                taskColor6 = GREEN;
            }


            //tasks
            if (currentTask == 1) {
                if (!motion) {
                    DrawRectangleLines(0, 0, 125, 125, GREEN);
                    DrawText("Task: Physics\nSlingshot the ball to the top-left corner", 100, 100, 40, BLACK);
                    DrawLineEx(spring.spring_start, ball.position, spring_thick, WHITE);
                    DrawCircleV(ball.position, ball.radius, ball.color);
                } else {
                    DrawText("COMPLETED", 100, 400, 100, GREEN);
                }
            } else if (currentTask == 2) {
                if (charge < 60000) {
                    DrawText("Task: Integers\nCharge the bar\n[Hold Spacebar]", 100, 100, 40, BLACK);
                    DrawRectangle(200, 400, 410, 50, BLACK);
                    DrawRectangle(205, 405, charge/150, 40, GREEN);
                    DrawText(TextFormat("%i %", charge/600), 400, 415, 25, GOLD);
                    if (IsKeyDown(KEY_SPACE)) {
                        charge += 100;
                        if (charge >= 60000) {
                            charge = 60000;
                        }
                    } else {
                        charge -= 50;
                        if (charge <= 0) {
                            charge = 0;
                        }
                    }
                } else {
                    DrawText("COMPLETED", 100, 400, 100, GREEN);
                }
            } else if (currentTask == 3) {
                if (!(bool1 && bool2 && bool3)) {
                    DrawText("Task: Booleans\nTurn on all the buttons", 100, 100, 40, BLACK);
                    //button1
                    DrawCircle(200, 400, 75, BLACK);
                    if (!bool1) {
                        DrawCircle(200, 400, 70, RED);
                    } else {
                        DrawCircle(200, 400, 70, GREEN);
                    }
                    if (CheckCollisionPointRec(GetMousePosition(), {138, 338, 125, 125}) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        bool1 = !bool1;
                    }
                    //button2
                    DrawCircle(400, 400, 75, BLACK);
                    if (!bool2) {
                        DrawCircle(400, 400, 70, RED);
                    } else {
                        DrawCircle(400, 400, 70, GREEN);
                    }
                    if (CheckCollisionPointRec(GetMousePosition(), {338, 338, 125, 125}) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        bool2 = !bool2;
                    }
                    //button3
                    DrawCircle(600, 400, 75, BLACK);
                    if (!bool3) {
                        DrawCircle(600, 400, 70, RED);
                    } else {
                        DrawCircle(600, 400, 70, GREEN);
                    }
                    if (CheckCollisionPointRec(GetMousePosition(), {538, 338, 125, 125}) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        bool3 = !bool3;
                    }
                } else {
                    DrawText("COMPLETED", 100, 400, 100, GREEN);
                }
            } else if (currentTask == 4) {
                if (dice != 6) {
                    DrawText("Task: Random Chance\nRoll a 6", 100, 100, 40, BLACK);
                    DrawRectangle(247, 247, 305, 305, BLACK);
                    DrawRectangle(250, 250, 300, 300, WHITE);
                    if (CheckCollisionPointRec(GetMousePosition(), {250, 250, 300, 300}) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        dice = GetRandomValue(1, 6);
                    }
                    if (dice == 1) {
                        DrawCircle(400, 400, 35, BLACK);
                    } else if (dice == 2) {
                        DrawCircle(300, 300, 35, BLACK);
                        DrawCircle(500, 500, 35, BLACK);
                    } else if (dice == 3) {
                        DrawCircle(300, 300, 35, BLACK);
                        DrawCircle(400, 400, 35, BLACK);
                        DrawCircle(500, 500, 35, BLACK);
                    } else if (dice == 4) {
                        DrawCircle(300, 300, 35, BLACK);
                        DrawCircle(500, 500, 35, BLACK);
                        DrawCircle(300, 500, 35, BLACK);
                        DrawCircle(500, 300, 35, BLACK);
                    } else if (dice == 5) {
                        DrawCircle(300, 300, 35, BLACK);
                        DrawCircle(500, 500, 35, BLACK);
                        DrawCircle(400, 400, 35, BLACK);
                        DrawCircle(300, 500, 35, BLACK);
                        DrawCircle(500, 300, 35, BLACK);
                    } else {
                        DrawCircle(300, 300, 35, BLACK);
                        DrawCircle(500, 500, 35, BLACK);
                        DrawCircle(300, 400, 35, BLACK);   
                        DrawCircle(500, 400, 35, BLACK);
                        DrawCircle(300, 500, 35, BLACK);
                        DrawCircle(500, 300, 35, BLACK);
                    }

                    DrawText(TextFormat("Value: %i", dice), 300, 600, 50, BLACK);
                } else {
                    DrawText("COMPLETED", 100, 400, 100, GREEN);
                }
            } else if (currentTask == 5) {
                if (inputText != "KEYBOARD") {
                    int key = GetCharPressed();
                    while (key > 0) {
                        if ((key >= 32) && (key <= 125) && (inputText.length() < 10)) {
                            inputText.push_back(static_cast<char>(key));
                        }
                        key = GetCharPressed();
                    }
                    if (IsKeyPressed(KEY_BACKSPACE) && !inputText.empty()) {
                        inputText.pop_back();
                    }
                    DrawText("Task: Keyboard\n Type KEYBOARD", 100, 100, 40, BLACK);
                    DrawRectangleLines(100, 350, 400, 75, BLACK);
                    DrawText(inputText.c_str(), 110, 360, 50, BLACK);
                } else {
                    DrawText("COMPLETED", 100, 400, 100, GREEN);
                }
            } else if (currentTask == 6) {
                if (clicks < 50) {
                    DrawText("Task: Mouse Clicks\n Click the button 50 times", 100, 100, 40, BLACK);
                    DrawCircle(300, 400, 105, BLACK);
                    if (CheckCollisionPointCircle(GetMousePosition(), {300, 400}, 100) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        DrawCircle(300, 400, 95, MAROON);
                        clicks++;
                    } else {
                        DrawCircle(300, 400, 100, RED);
                    }
                    int countX = 290;
                    if (clicks >= 10) {
                        countX = 280; 
                    }
                    DrawText(TextFormat("%i", clicks), countX, 525, 50, BLACK);
                } else {
                    DrawText("COMPLETED", 100, 400, 100, GREEN);
                }
            }
            
        }
        EndDrawing();
        std::cout << "\n\n" << GetFPS() << "FPS\n\n";
    }
    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
//DrawText(TextFormat("%i", GetMouseX()), 100, 100, 100, RED);
//DrawText(TextFormat("%i", GetMouseY()), 100, 200, 100, RED);
