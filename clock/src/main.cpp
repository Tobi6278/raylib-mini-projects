#include <raylib.h>

int main() {
    const int screen_width = 600;
    const int screen_height = 600;

    float radius = 250;
    float secAngle = 0;
    float minAngle = 0;

    InitWindow(screen_width, screen_height, "Clock");
    SetTargetFPS(60);

    Vector2 center = { screen_width / 2.0f, screen_height / 2.0f };

    Rectangle secHand = { center.x, center.y, 5, 260 };
    Rectangle minHand = { center.x, center.y, 5, 230 };

    Vector2 secOrigin = { secHand.width / 2, secHand.height - 20 };
    Vector2 minOrigin = { minHand.width / 2, minHand.height - 20 };

    float timeAcc = 0.0f;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        timeAcc += dt;

        if (timeAcc >= 1.0f) {
            secAngle += 6.0f;
            minAngle += 0.1f;
            timeAcc -= 1.0f;
        }

        if (secAngle >= 360) secAngle -= 360;
        if (minAngle >= 360) minAngle -= 360;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawCircleV(center, radius + 5, BLACK);
        DrawCircleV(center, radius, BLUE);
        DrawCircleV(center, 10, BLACK);

        DrawRectanglePro(secHand, secOrigin, secAngle, BLACK);
        DrawRectanglePro(minHand, minOrigin, minAngle, BLACK);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
