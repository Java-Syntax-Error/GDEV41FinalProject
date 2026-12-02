#pragma once
#include <raylib.h>
#include <raymath.h>
#include <vector>
#include "entt.hpp"
#include "components.hpp"
#include <fstream>
#include <array>

std::vector<Rectangle> ExtractWhiteWalls(Image mapImg, int cellSize = 4) {
    std::vector<Rectangle> rawSlices;
    for (int y = 0; y < mapImg.height; y += cellSize) {
        int runStart = -1;
        for (int x = 0; x < mapImg.width; x += cellSize) {
            Color c = GetImageColor(mapImg, x + cellSize / 2, y + cellSize / 2);
            bool isWhiteWall = (c.r > 235 && c.g > 235 && c.b > 235);
            bool isEmpty = (c.r < 10 && c.g < 10 && c.b < 10);

            if ((isWhiteWall || isEmpty) && runStart == -1) {
                runStart = x;
            } else if (!(isWhiteWall || isEmpty) && runStart != -1) {
                rawSlices.push_back({ (float)runStart, (float)y, (float)(x - runStart), (float)cellSize });
                runStart = -1;
            }
        }
        if (runStart != -1) {
            rawSlices.push_back({ (float)runStart, (float)y, (float)(mapImg.width - runStart), (float)cellSize });
        }
    }

    std::vector<Rectangle> mergedWalls;
    std::vector<bool> used(rawSlices.size(), false);

    for (size_t i = 0; i < rawSlices.size(); ++i) {
        if (used[i]) continue;
        Rectangle current = rawSlices[i];
        used[i] = true;

        bool extended = true;
        while (extended) {
            extended = false;
            for (size_t j = i + 1; j < rawSlices.size(); ++j) {
                if (!used[j] &&
                    fabsf(rawSlices[j].x - current.x) < 0.1f &&
                    fabsf(rawSlices[j].width - current.width) < 0.1f &&
                    fabsf(rawSlices[j].y - (current.y + current.height)) < 0.1f) {
                    current.height += rawSlices[j].height;
                    used[j] = true;
                    extended = true;
                }
            }
        }
        mergedWalls.push_back(current);
    }

    return mergedWalls;
}

Texture2D CreateLightEffect(int screenSize, float innerRadius, float outerRadius) {
    Image img = GenImageColor(screenSize, screenSize, BLACK);
    Vector2 center = { screenSize / 2.0f, screenSize / 2.0f };

    for (int y = 0; y < screenSize; y++) {
        for (int x = 0; x < screenSize; x++) {
            float dist = Vector2Distance({ (float)x, (float)y }, center);
            if (dist <= innerRadius) {
                ImageDrawPixel(&img, x, y, BLANK);
            } else if (dist < outerRadius) {
                float t = (dist - innerRadius) / (outerRadius - innerRadius);
                unsigned char alpha = (unsigned char)(t * 255.0f);
                ImageDrawPixel(&img, x, y, { 0, 0, 0, alpha });
            }
        }
    }

    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    return tex;
}

inline void PlayerInputSystem(entt::registry& registry) {
    auto view = registry.view<PlayerTag, VelocityComponent>();
    for (auto entity : view) {
        auto& vel = view.get<VelocityComponent>(entity);
        Vector2 move = { 0.0f, 0.0f };

        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) move.y -= 1.0f;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) move.y += 1.0f;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) move.x -= 1.0f;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) move.x += 1.0f;

        if (Vector2Length(move) > 0.0f) move = Vector2Normalize(move);
        vel.velocity = Vector2Scale(move, vel.speed);
    }
}

inline void SpriteAnimationSystem(entt::registry& registry, float dt) {
    auto view = registry.view<VelocityComponent, SpriteComponent>();
    for (auto entity : view) {
        const auto& vel = view.get<VelocityComponent>(entity);
        auto& sprite = view.get<SpriteComponent>(entity);

        bool moving = (vel.velocity.x != 0.0f || vel.velocity.y != 0.0f);
        if (moving) {
            if (fabsf(vel.velocity.x) > fabsf(vel.velocity.y)) {
                sprite.currentRow = (vel.velocity.x < 0.0f) ? 1 : 2;
            } else {
                sprite.currentRow = (vel.velocity.y < 0.0f) ? 3 : 0;
            }

            sprite.animTimer += dt;
            if (sprite.animTimer >= sprite.animSpeed) {
                sprite.animTimer = 0.0f;
                sprite.stepIndex = (sprite.stepIndex + 1) % 4;
            }
        } else {
            sprite.stepIndex = 1;
            sprite.animTimer = 0.0f;
        }
    }
}

inline void SpriteRenderSystem(entt::registry& registry) {
    constexpr int walkCycle[4] = { 0, 1, 2, 1 };

    auto view = registry.view<PositionComponent, SpriteComponent>();
    for (auto entity : view) {
        const auto& pos = view.get<PositionComponent>(entity);
        const auto& sprite = view.get<SpriteComponent>(entity);

        float frameW = (float)sprite.texture.width / sprite.cols;
        float frameH = (float)sprite.texture.height / sprite.rows;
        int colFrame = walkCycle[sprite.stepIndex];

        Rectangle source = {
            colFrame * frameW,
            sprite.currentRow * frameH,
            frameW,
            frameH
        };

        Rectangle dest = {
            pos.position.x,
            pos.position.y,
            sprite.renderWidth,
            sprite.renderHeight
        };

        Vector2 origin = { sprite.renderWidth / 2.0f, sprite.renderHeight / 2.0f };
        DrawTexturePro(sprite.texture, source, dest, origin, 0.0f, WHITE);
    }
}

inline void MovementCollisionSystem(entt::registry& registry, const std::vector<Rectangle>& walls, float dt) {
    auto view = registry.view<PositionComponent, VelocityComponent, ColliderComponent>();
    for (auto entity : view) {
        auto& pos = view.get<PositionComponent>(entity);
        const auto& vel = view.get<VelocityComponent>(entity);
        const auto& col = view.get<ColliderComponent>(entity);

        pos.position.x += vel.velocity.x * dt;
        Rectangle boxX = { pos.position.x - col.width / 2.0f, pos.position.y - col.height / 2.0f, col.width, col.height };
        for (const auto& wall : walls) {
            if (CheckCollisionRecs(boxX, wall)) {
                pos.position.x -= vel.velocity.x * dt;
                break;
            }
        }

        pos.position.y += vel.velocity.y * dt;
        Rectangle boxY = { pos.position.x - col.width / 2.0f, pos.position.y - col.height / 2.0f, col.width, col.height };
        for (const auto& wall : walls) {
            if (CheckCollisionRecs(boxY, wall)) {
                pos.position.y -= vel.velocity.y * dt;
                break;
            }
        }
    }
}

inline void AttachRandomTask(entt::registry& registry, entt::entity fuseEntity) {
    registry.remove<
        SlingshotTaskComponent,
        ChargeTaskComponent,
        ToggleTaskComponent,
        DiceTaskComponent,
        TypingTaskComponent,
        ClickTaskComponent
    >(fuseEntity);

    int roll = GetRandomValue(1, 6);
    switch (roll) {
        case 1: registry.emplace<SlingshotTaskComponent>(fuseEntity); break;
        case 2: registry.emplace<ChargeTaskComponent>(fuseEntity); break;
        case 3: registry.emplace<ToggleTaskComponent>(fuseEntity); break;
        case 4: registry.emplace<DiceTaskComponent>(fuseEntity); break;
        case 5: registry.emplace<TypingTaskComponent>(fuseEntity); break;
        case 6: registry.emplace<ClickTaskComponent>(fuseEntity); break;
    }
}

inline void SpawnRandomFuses(entt::registry& registry, const std::vector<Rectangle>& walls, Image mapImg, Texture2D fuseTexture, int amountOfFuses, float fuseMaxDuration, float openHoldDuration) {
    auto existing = registry.view<FuseComponent>();
    registry.destroy(existing.begin(), existing.end());

    std::vector<FuseSpawnCandidate> candidates;

    float frameW = (float)fuseTexture.width / 2.0f;
    float frameH = (float)fuseTexture.height;
    float renderW = 36.0f;
    float renderH = renderW * (frameH / frameW);
    float halfThickness = renderH / 2.0f;

    auto isWhiteWallPixel = [&](float x, float y) {
        int px = (int)x;
        int py = (int)y;
        if (px < 0 || px >= mapImg.width || py < 0 || py >= mapImg.height) return false;
        Color c = GetImageColor(mapImg, px, py);
        return (c.r > 235 && c.g > 235 && c.b > 235);
    };

    auto isFloorPixel = [&](float x, float y) {
        int px = (int)x;
        int py = (int)y;
        if (px < 0 || px >= mapImg.width || py < 0 || py >= mapImg.height) return false;
        Color c = GetImageColor(mapImg, px, py);

        bool isWall = (c.r > 235 && c.g > 235 && c.b > 235);
        bool isEmpty = (c.r < 10 && c.g < 10 && c.b < 10);
        bool isGrass = ((int)c.g > (int)c.r + 20 && (int)c.g > (int)c.b + 30);

        return !isWall && !isEmpty && !isGrass;
    };

    for (const auto& w : walls) {
        if (w.width >= w.height && w.width >= 60.0f) {
            for (float sx = w.x + 30.0f; sx <= w.x + w.width - 30.0f; sx += 64.0f) {
                if (isWhiteWallPixel(sx, w.y + w.height - 4.0f) &&
                    isFloorPixel(sx, w.y + w.height + 12.0f) &&
                    isFloorPixel(sx - 16.0f, w.y + w.height + 12.0f) &&
                    isFloorPixel(sx + 16.0f, w.y + w.height + 12.0f)) {
                    candidates.push_back({ { sx, w.y + w.height + halfThickness }, 0 });
                }
                if (isWhiteWallPixel(sx, w.y + 4.0f) &&
                    isFloorPixel(sx, w.y - 12.0f) &&
                    isFloorPixel(sx - 16.0f, w.y - 12.0f) &&
                    isFloorPixel(sx + 16.0f, w.y - 12.0f)) {
                    candidates.push_back({ { sx, w.y - halfThickness }, 3 });
                }
            }
        } else if (w.height > w.width && w.height >= 60.0f) {
            for (float sy = w.y + 30.0f; sy <= w.y + w.height - 30.0f; sy += 64.0f) {
                if (isWhiteWallPixel(w.x + 4.0f, sy) &&
                    isFloorPixel(w.x - 12.0f, sy) &&
                    isFloorPixel(w.x - 12.0f, sy - 16.0f) &&
                    isFloorPixel(w.x - 12.0f, sy + 16.0f)) {
                    candidates.push_back({ { w.x - halfThickness, sy }, 1 });
                }
                if (isWhiteWallPixel(w.x + w.width - 4.0f, sy) &&
                    isFloorPixel(w.x + w.width + 12.0f, sy) &&
                    isFloorPixel(w.x + w.width + 12.0f, sy - 16.0f) &&
                    isFloorPixel(w.x + w.width + 12.0f, sy + 16.0f)) {
                    candidates.push_back({ { w.x + w.width + halfThickness, sy }, 2 });
                }
            }
        }
    }

    for (int i = (int)candidates.size() - 1; i > 0; i--) {
        int j = GetRandomValue(0, i);
        std::swap(candidates[i], candidates[j]);
    }

    std::vector<Vector2> chosenPositions;
    std::vector<bool> used(candidates.size(), false);

    float minSpacing = 420.0f;
    const float absoluteFloor = 64.0f;

    while ((int)chosenPositions.size() < amountOfFuses && minSpacing >= absoluteFloor) {
        bool placedAnyInPass = false;

        for (size_t i = 0; i < candidates.size(); ++i) {
            if ((int)chosenPositions.size() >= amountOfFuses) break;
            if (used[i]) continue;

            bool tooClose = false;
            for (const auto& placed : chosenPositions) {
                if (Vector2Distance(candidates[i].position, placed) < minSpacing) {
                    tooClose = true;
                    break;
                }
            }
            if (tooClose) continue;

            used[i] = true;
            chosenPositions.push_back(candidates[i].position);
            placedAnyInPass = true;

            entt::entity fuseEntity = registry.create();
            registry.emplace<PositionComponent>(fuseEntity, candidates[i].position);

            FuseComponent fuse;
            fuse.fuseIndex = (int)chosenPositions.size();
            fuse.texture = fuseTexture;
            fuse.isFixed = false;
            fuse.openProgress = 0.0f;
            fuse.openDuration = openHoldDuration;
            fuse.remainingTime = 0.0f;
            fuse.maxDuration = fuseMaxDuration;
            fuse.faceDirection = candidates[i].faceDirection;
            registry.emplace<FuseComponent>(fuseEntity, fuse);
            AttachRandomTask(registry, fuseEntity);
        }

        if (!placedAnyInPass) {
            minSpacing -= 50.0f;
        }
    }
}

inline void FuseSystem(entt::registry& registry, Vector2 playerPos, float dt, bool freezeTimers = false) {
    auto view = registry.view<FuseComponent, PositionComponent>();
    const float interactRadius = 50.0f;

    for (auto entity : view) {
        auto& fuse = view.get<FuseComponent>(entity);
        const auto& pos = view.get<PositionComponent>(entity);
        float dist = Vector2Distance(playerPos, pos.position);

        if (fuse.isFixed) {
            if (!freezeTimers) {
                fuse.remainingTime -= dt;
                if (fuse.remainingTime <= 0.0f) {
                    fuse.isOpened = false;
                    fuse.isFixed = false;
                    fuse.openProgress = 0.0f;
                    fuse.remainingTime = 0.0f;
                    AttachRandomTask(registry, entity);
                }
            }
            continue;
        }

        if (dist > interactRadius || (registry.all_of<ActiveTaskTag>(entity) && IsKeyPressed(KEY_ESCAPE))) {
            if (fuse.isOpened || fuse.openProgress > 0.0f) {
                fuse.isOpened = false;
                fuse.openProgress = 0.0f;
                registry.remove<ActiveTaskTag>(entity);
                AttachRandomTask(registry, entity);
            }
            continue;
        }

        if (fuse.isOpened) continue;

        if (IsKeyDown(KEY_O)) {
            fuse.openProgress += dt;
            if (fuse.openProgress >= fuse.openDuration) {
                fuse.openProgress = fuse.openDuration;
                fuse.isOpened = true;
                registry.emplace_or_replace<ActiveTaskTag>(entity);
            }
        } else {
            fuse.openProgress = 0.0f;
        }
    }
}

inline void FuseRenderSystem(entt::registry& registry, Vector2 playerPos) {
    auto view = registry.view<FuseComponent, PositionComponent>();
    float interactRadius = 50.0f;

    for (auto entity : view) {
        const auto& fuse = view.get<FuseComponent>(entity);
        const auto& pos = view.get<PositionComponent>(entity);

        float frameW = (float)fuse.texture.width / 2.0f;
        float frameH = (float)fuse.texture.height;
        int col = fuse.isFixed ? 1 : 0;

        Rectangle source = { col * frameW, 0.0f, frameW, frameH };

        float renderW = 36.0f;
        float renderH = renderW * (frameH / frameW);

        Rectangle dest = { pos.position.x, pos.position.y, renderW, renderH };
        Vector2 origin = { renderW / 2.0f, renderH / 2.0f };

        float rotation = 0.0f;
        if (fuse.faceDirection == 0) rotation = 180.0f;
        else if (fuse.faceDirection == 1) rotation = 270.0f;
        else if (fuse.faceDirection == 2) rotation = 90.0f;
        else if (fuse.faceDirection == 3) rotation = 0.0f;

        DrawTexturePro(fuse.texture, source, dest, origin, rotation, WHITE);

        if (!fuse.isFixed && Vector2Distance(playerPos, pos.position) <= interactRadius) {
            DrawText("Hold [O] to Open", (int)(pos.position.x - 52), (int)(pos.position.y - 42), 14, YELLOW);

            if (fuse.openProgress > 0.0f) {
                float barWidth = 54.0f;
                float barHeight = 8.0f;
                float ratio = fuse.openProgress / fuse.openDuration;

                int barX = (int)(pos.position.x - barWidth / 2.0f);
                int barY = (int)(pos.position.y - 26.0f);

                DrawRectangle(barX, barY, (int)barWidth, (int)barHeight, DARKGRAY);
                DrawRectangle(barX, barY, (int)(barWidth * ratio), (int)barHeight, GREEN);
                DrawRectangleLines(barX, barY, (int)barWidth, (int)barHeight, WHITE);
            }
        }
    }
}

inline bool AreAllFusesFixed(entt::registry& registry) {
    auto view = registry.view<FuseComponent>();
    if (view.empty()) return false;

    for (auto entity : view) {
        if (!view.get<FuseComponent>(entity).isFixed) {
            return false;
        }
    }
    return true;
}

inline void FuseTimerHUDSystem(entt::registry& registry) {
    auto view = registry.view<FuseComponent>();

    std::vector<const FuseComponent*> fuses;
    for (auto entity : view) {
        fuses.push_back(&view.get<FuseComponent>(entity));
    }
    std::sort(fuses.begin(), fuses.end(), [](const FuseComponent* a, const FuseComponent* b) {
        return a->fuseIndex < b->fuseIndex;
    });

    const int startX = 16;
    const int startY = 16;
    const int barW = 210;
    const int barH = 24;
    const int spacingY = 30;

    for (size_t i = 0; i < fuses.size(); ++i) {
        const FuseComponent* f = fuses[i];
        int y = startY + (int)i * spacingY;

        if (!f->isFixed) {
            DrawRectangle(startX, y, barW, barH, MAROON);
            DrawRectangleLines(startX, y, barW, barH, WHITE);

            const char* label = TextFormat("Fuse %d: Not Fixed Yet", f->fuseIndex);
            int textW = MeasureText(label, 14);
            DrawText(label, startX + (barW - textW) / 2, y + (barH - 14) / 2, 14, WHITE);
        } else {
            float ratio = f->remainingTime / f->maxDuration;
            if (ratio < 0.0f) ratio = 0.0f;
            if (ratio > 1.0f) ratio = 1.0f;

            Color fillCol = (ratio > 0.35f) ? DARKGREEN : ORANGE;
            DrawRectangle(startX, y, barW, barH, DARKGRAY);
            DrawRectangle(startX, y, (int)(barW * ratio), barH, fillCol);
            DrawRectangleLines(startX, y, barW, barH, WHITE);

            const char* label = TextFormat("Fuse %d: %.1fs", f->fuseIndex, f->remainingTime);
            int textW = MeasureText(label, 14);
            DrawText(label, startX + (barW - textW) / 2, y + (barH - 14) / 2, 14, WHITE);
        }
    }
}

inline void CompleteActiveTask(entt::registry& registry, entt::entity entity) {
    for (auto other : registry.view<FuseComponent>()) {
        auto& f = registry.get<FuseComponent>(other);
        if (f.isFixed) {
            f.remainingTime = fminf(f.maxDuration, f.remainingTime + 5.0f);
        }
    }

    if (auto* fuse = registry.try_get<FuseComponent>(entity)) {
        fuse->isFixed = true;
        fuse->remainingTime = fuse->maxDuration;
    }
    registry.remove<ActiveTaskTag>(entity);
}

inline void TaskUpdateSystem(entt::registry& registry, float dt) {
    for (auto entity : registry.view<ActiveTaskTag, SlingshotTaskComponent>()) {
        auto& t = registry.get<SlingshotTaskComponent>(entity);
        Vector2 mouse = GetMousePosition();

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointCircle(mouse, t.ballPos, t.radius)) {
            t.dragging = true;
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            t.dragging = false;
        }

        if (t.dragging) {
            t.ballPos = mouse;
            t.ballVel = { 0.0f, 0.0f };
        } else {
            Vector2 d = Vector2Subtract(t.ballPos, t.anchor);
            float len = Vector2Length(d);
            Vector2 springForce = (len > 0.001f)
                ? Vector2Scale(Vector2Normalize(d), -t.k * (len - t.restLength))
                : Vector2Zero();
            Vector2 dampingForce = Vector2Scale(t.ballVel, -t.damping);
            Vector2 accel = Vector2Add(Vector2Add({ 0.0f, 1000.0f }, springForce), dampingForce);

            t.ballVel = Vector2Add(t.ballVel, Vector2Scale(accel, dt));
            t.ballPos = Vector2Add(t.ballPos, Vector2Scale(t.ballVel, dt));
        }

        if (CheckCollisionPointRec(t.ballPos, t.targetZone)) {
            CompleteActiveTask(registry, entity);
        }
    }

    for (auto entity : registry.view<ActiveTaskTag, ChargeTaskComponent>()) {
        auto& t = registry.get<ChargeTaskComponent>(entity);
        if (IsKeyDown(KEY_SPACE)) t.charge += (int)(6000.0f * dt);
        else t.charge -= (int)(3000.0f * dt);

        if (t.charge < 0) t.charge = 0;
        if (t.charge >= t.maxCharge) {
            t.charge = t.maxCharge;
            CompleteActiveTask(registry, entity);
        }
    }

    for (auto entity : registry.view<ActiveTaskTag, ToggleTaskComponent>()) {
        auto& t = registry.get<ToggleTaskComponent>(entity);
        Vector2 mouse = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointCircle(mouse, { 250.0f, 420.0f }, 55.0f)) t.b1 = !t.b1;
            if (CheckCollisionPointCircle(mouse, { 400.0f, 420.0f }, 55.0f)) t.b2 = !t.b2;
            if (CheckCollisionPointCircle(mouse, { 550.0f, 420.0f }, 55.0f)) t.b3 = !t.b3;
        }
        if (t.b1 && t.b2 && t.b3) CompleteActiveTask(registry, entity);
    }

    for (auto entity : registry.view<ActiveTaskTag, DiceTaskComponent>()) {
        auto& t = registry.get<DiceTaskComponent>(entity);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(), { 275.0f, 290.0f, 250.0f, 250.0f })) {
            t.value = GetRandomValue(1, 6);
            if (t.value == t.targetValue) CompleteActiveTask(registry, entity);
        }
    }

    for (auto entity : registry.view<ActiveTaskTag, TypingTaskComponent>()) {
        auto& t = registry.get<TypingTaskComponent>(entity);
        int key = GetCharPressed();
        while (key > 0) {
            if (key >= 32 && key <= 125 && t.currentInput.length() < 12) {
                t.currentInput.push_back((char)key);
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !t.currentInput.empty()) {
            t.currentInput.pop_back();
        }
        if (t.currentInput == t.targetWord) CompleteActiveTask(registry, entity);
    }

    for (auto entity : registry.view<ActiveTaskTag, ClickTaskComponent>()) {
        auto& t = registry.get<ClickTaskComponent>(entity);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointCircle(GetMousePosition(), { 400.0f, 430.0f }, 85.0f)) {
            t.clicks++;
            if (t.clicks >= t.targetClicks) CompleteActiveTask(registry, entity);
        }
    }
}

inline void TaskRenderSystem(entt::registry& registry) {
    if (registry.view<ActiveTaskTag>().empty()) return;

    DrawRectangle(120, 120, 560, 560, Fade(DARKBLUE, 0.95f));
    DrawRectangleLinesEx({ 120, 120, 560, 560 }, 4.0f, WHITE);
    DrawText("[ESC] Cancel", 540, 135, 18, LIGHTGRAY);

    for (auto entity : registry.view<ActiveTaskTag, SlingshotTaskComponent>()) {
        const auto& t = registry.get<SlingshotTaskComponent>(entity);
        DrawText("Slingshot ball to green zone", 150, 145, 24, WHITE);
        DrawRectangleRec(t.targetZone, Fade(GREEN, 0.4f));
        DrawRectangleLinesEx(t.targetZone, 3.0f, GREEN);
        DrawLineEx(t.anchor, t.ballPos, 5.0f, WHITE);
        DrawCircleV(t.ballPos, t.radius, RED);
    }

    for (auto entity : registry.view<ActiveTaskTag, ChargeTaskComponent>()) {
        const auto& t = registry.get<ChargeTaskComponent>(entity);
        DrawText("Hold [SPACEBAR] to charge", 150, 160, 26, WHITE);
        DrawRectangle(195, 395, 410, 50, BLACK);
        DrawRectangle(200, 400, (int)(400.0f * ((float)t.charge / t.maxCharge)), 40, GREEN);
        DrawText(TextFormat("%i%%", (t.charge * 100) / t.maxCharge), 375, 410, 24, GOLD);
    }

    for (auto entity : registry.view<ActiveTaskTag, ToggleTaskComponent>()) {
        const auto& t = registry.get<ToggleTaskComponent>(entity);
        DrawText("Turn all switches GREEN", 150, 160, 26, WHITE);
        DrawCircle(250, 420, 55, t.b1 ? GREEN : RED);
        DrawCircle(400, 420, 55, t.b2 ? GREEN : RED);
        DrawCircle(550, 420, 55, t.b3 ? GREEN : RED);
    }

    for (auto entity : registry.view<ActiveTaskTag, DiceTaskComponent>()) {
        const auto& t = registry.get<DiceTaskComponent>(entity);
        DrawText("Click die to roll a 6", 150, 160, 26, WHITE);
        DrawRectangle(275, 290, 250, 250, WHITE);
        DrawText(TextFormat("%i", t.value), 380, 385, 70, BLACK);
    }

    for (auto entity : registry.view<ActiveTaskTag, TypingTaskComponent>()) {
        const auto& t = registry.get<TypingTaskComponent>(entity);
        DrawText("Type: KEYBOARD", 150, 160, 26, WHITE);
        DrawRectangleLines(180, 370, 440, 65, WHITE);
        DrawText(t.currentInput.c_str(), 195, 385, 40, YELLOW);
    }

    for (auto entity : registry.view<ActiveTaskTag, ClickTaskComponent>()) {
        const auto& t = registry.get<ClickTaskComponent>(entity);
        DrawText("Click button 50 times", 150, 160, 26, WHITE);
        DrawCircle(400, 430, 85, RED);
        DrawText(TextFormat("%i / %i", t.clicks, t.targetClicks), 345, 540, 28, WHITE);
    }
}