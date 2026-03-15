/* TODO: Dynamic Velocity based on where the ball hit the paddle */

#include <raylib.h>

#define TOP_BOUND 20
#define BOTTOM_BOUND 580
#define LEFT_BOUND 10
#define RIGHT_BOUND 790

typedef struct {
    Rectangle Rect;
} Player;

typedef struct {
    float centerX, centerY;
    float radius;
    Color color;
    Vector2 velocity;
} Circle;

void DrawPlayer(Player player) {
    DrawRectangleRec(player.Rect, RAYWHITE);
}

void Reset(Player *player, Circle *ball, Rectangle *enemy) {
    (*player).Rect = (Rectangle){ .x = 10.0f, .y = 250.0f, .width = 20, .height = 100 };

    *ball = (Circle){
        .radius = 12.0f,
        .centerX = 400 - ball->radius,
        .centerY = 300 - ball->radius,
        .color = RAYWHITE,
        .velocity = {0, 0}
    };
    ball->velocity.x = GetRandomValue(5, 10) * (GetRandomValue(0,1) ? 1 : -1);
    ball->velocity.y = GetRandomValue(5, 10) * (GetRandomValue(0,1) ? 1 : -1);

    *enemy = (Rectangle){ .x = (float)(RIGHT_BOUND - 20), .y = 250.0f, .width = 20, .height = 100 };
}

int main() {
    InitWindow(800, 600, "Pong Game");
    SetTargetFPS(60);

    Player player = {
        { .x = (float)LEFT_BOUND, .y = 250.0f, .width = 20, .height = 100 }
    };

    Rectangle enemy = { .width = 20, .x = (float)(RIGHT_BOUND - 20), .y = 250.0f, .height = 100 };

    Circle ball = {
        .radius = 12.0f,
        .centerX = 400 - ball.radius,
        .centerY = 300 - ball.radius,
        .color = RAYWHITE,
        .velocity = {0, 0}
    };

    ball.velocity.x = GetRandomValue(6, 8) * (GetRandomValue(0,1) ? 1 : -1);
    ball.velocity.y = GetRandomValue(6, 8) * (GetRandomValue(0,1) ? 1 : -1);

    int paused = 0;
    int gameover = 0;
    int won = 0;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ENTER) && !gameover) {
            paused = !paused;
        }

        if (!paused) {
            //update player pos
            if (IsKeyDown(KEY_UP)) {
                if (player.Rect.y >= TOP_BOUND) {
                    player.Rect.y -= 8.0f;
                }
            }
            if (IsKeyDown(KEY_DOWN)) {
                if (player.Rect.y <= (BOTTOM_BOUND - player.Rect.height)) {
                    player.Rect.y += 8.0f;
                }
            }
            // enemy paddle ai
            if (ball.centerY < (enemy.y + enemy.height / 2) && ball.centerX > 370) {
                if (enemy.y >= TOP_BOUND) {
                    enemy.y -= 5.0f;
                }
            } else if (ball.centerY > (enemy.y + enemy.height / 2) && ball.centerX > 370) {
                if (enemy.y <= (BOTTOM_BOUND - enemy.height)) {
                    enemy.y += 5.0f;
                }
            }

            // win/lose
            if ((ball.centerX - ball.radius) <= LEFT_BOUND) {
                paused = 1;
                gameover = 1;
                won = 0;
            }

            if ((ball.centerX + ball.radius) >= RIGHT_BOUND) {
                paused = 1;
                gameover = 1;
                won = 1;
            }

            // check collisions
            Vector2 center = { .x = ball.centerX, .y = ball.centerY };

            if (CheckCollisionCircleRec(center, ball.radius, player.Rect)) {
                ball.velocity.x *= -1;
            }

            if (CheckCollisionCircleRec(center, ball.radius, enemy)) {
                ball.velocity.x *= -1;
            }
            // check ball collision with top and bottom
            if ((ball.centerY - ball.radius) <= TOP_BOUND && ball.velocity.y < 0) {
                ball.velocity.y = ball.velocity.y * -1;
            }
            if ((ball.centerY + ball.radius) >= BOTTOM_BOUND && ball.velocity.y > 0) {
                ball.velocity.y = ball.velocity.y * -1;
            }

            // update ball pos
            ball.centerX += ball.velocity.x;
            ball.centerY += ball.velocity.y;
        } else {
            if (IsKeyDown(KEY_R)) {
                paused = 0;
                Reset(&player, &ball, &enemy);
            }
        }

        BeginDrawing();
            ClearBackground(BLACK);

            DrawPlayer(player);
            DrawRectangleRec(enemy, RAYWHITE);

            DrawCircle(ball.centerX, ball.centerY, ball.radius, ball.color);

            if (paused && gameover) {
                if (won) {
                DrawText("YOU WIN!", (800 - MeasureText("YOU WIN!", 50)) / 2, 550/2 , 50, YELLOW);
                } else {

                DrawText("YOU LOSE!", (800 - MeasureText("YOU LOSE!", 50)) / 2, 550/2 , 50, RED);
                }
            }

            if (paused && !gameover) {
                DrawText("PAUSED", (800 - MeasureText("PAUSED", 50)) / 2, 550/2 , 50, GRAY);
            }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
