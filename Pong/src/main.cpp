#include <raylib.h>
#include <iostream>
#include "raymath.h"
#include <cmath>

int main(){
    const int screen_width = 1280;   
    const int screen_height = 800;
    float ball_speed = 7;
    const float radius = 20;
    Vector2 ballPos = {screen_width/2, screen_height/2};
    
    int x_multiplier = 1;
    int y_multiplier = 1;

    InitWindow(screen_width, screen_height, "Pong Game");
    SetTargetFPS(60);

    //RECTS
    Rectangle paddle1 = {0, screen_height / 2 - 40, 20,80};
    Rectangle paddle2 = {screen_width - 20, screen_height / 2 - 40, 20,80};

    while(WindowShouldClose() == false){

        //playercontrol
        if(IsKeyDown(KEY_W) && paddle1.y >= 0){
            paddle1.y -= 7;
        }
        if(IsKeyDown(KEY_S) && paddle1.y <= screen_height - paddle1.height){
            paddle1.y += 7;
        }

        ballPos.x -= ball_speed * x_multiplier;
        ballPos.y -= ball_speed * y_multiplier;

        float error = GetRandomValue(-7,7);
        ball_speed += 0.01;

        paddle2.y = (ballPos.y - paddle2.height / 2) + error;

        if(CheckCollisionCircleRec(ballPos, radius, paddle1) || CheckCollisionCircleRec(ballPos, radius, paddle2)){
            x_multiplier *= -1;
        }

        if(ballPos.y <= radius || ballPos.y >= screen_height - radius){
            y_multiplier *= -1;
        }

        if(ballPos.x <= radius || ballPos.x >= screen_width - radius){
            ballPos = {screen_width/2, screen_height/2};
            ball_speed = 7;
        }


        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawCircleV(ballPos, radius, BLUE);
        DrawRectangle(paddle1.x, paddle1.y, paddle1.width, paddle1.height, BLUE);
        DrawRectangle(paddle2.x, paddle2.y, paddle2.width, paddle2.height, BLUE);
        DrawLine(screen_width/2, 0, screen_width/2, screen_height, BLUE);

        EndDrawing();

    }


    CloseWindow();


    return 0;
}
