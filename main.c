#include <math.h>
#include <raylib.h>
#include <raymath.h>

#define TOP_BOUND 20
#define BOTTOM_BOUND 580
#define LEFT_BOUND 10
#define RIGHT_BOUND 790

#define MAX_BOUNCE_ANGLE (60 * DEG2RAD)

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

void Reset(Player *player, Circle *ball, Rectangle *enemy,
           int *paused, int *gameover, int *won)
{
    player->Rect = (Rectangle){LEFT_BOUND, 250, 20, 100};

    ball->radius = 12;
    ball->centerX = 400;
    ball->centerY = 300;
    ball->color = RAYWHITE;

    ball->velocity.x = GetRandomValue(6, 8) * (GetRandomValue(0,1) ? 1 : -1);
    ball->velocity.y = GetRandomValue(6, 8) * (GetRandomValue(0,1) ? 1 : -1);

    *enemy = (Rectangle){RIGHT_BOUND - 20, 250, 20, 100};

    *paused = 0;
    *gameover = 0;
    *won = 0;
}

int main() {

    InitWindow(800, 600, "Pong");
    SetTargetFPS(60);

    Player player = {{LEFT_BOUND,250,20,100}};
    Rectangle enemy = {RIGHT_BOUND-20,250,20,100};

    Circle ball = {
        .centerX = 400,
        .centerY = 300,
        .radius = 12,
        .color = RAYWHITE,
        .velocity = {GetRandomValue(6, 8) * (GetRandomValue(0,1) ? 1 : -1), GetRandomValue(6, 8) * (GetRandomValue(0,1) ? 1 : -1)}
    };

    int paused = 0;
    int gameover = 0;
    int won = 0;

    while (!WindowShouldClose()) {

        if (IsKeyPressed(KEY_ENTER) && !gameover)
            paused = !paused;

        if (!paused) {

            if (IsKeyDown(KEY_UP) && player.Rect.y >= TOP_BOUND)
                player.Rect.y -= 8;

            if (IsKeyDown(KEY_DOWN) && player.Rect.y <= (BOTTOM_BOUND - player.Rect.height))
                player.Rect.y += 8;

            if (ball.centerX > GetScreenWidth()/2 - 100) {

                float enemyCenter = enemy.y + enemy.height/2;
		float diff = ball.centerY - enemyCenter;

		if (fabsf(diff) > 5) {
		    if (ball.centerY < enemyCenter && enemy.y >= TOP_BOUND)
			enemy.y -= 6;

		    if (ball.centerY > enemyCenter && enemy.y <= (BOTTOM_BOUND - enemy.height))
			enemy.y += 6;
		}
            }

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

            Vector2 center = {ball.centerX, ball.centerY};

            if (CheckCollisionCircleRec(center, ball.radius, player.Rect) &&
                ball.velocity.x < 0)
            {
                float relative =
                (ball.centerY - (player.Rect.y + player.Rect.height/2)) /
                (player.Rect.height/2);

                if (relative > 1) relative = 1;
                if (relative < -1) relative = -1;

                float angle = relative * MAX_BOUNCE_ANGLE;

                float speed = sqrtf(ball.velocity.x * ball.velocity.x +
                                    ball.velocity.y * ball.velocity.y);

                ball.velocity.x = speed * cosf(angle);
                ball.velocity.y = speed * sinf(angle);

                ball.centerX = player.Rect.x + player.Rect.width + ball.radius;
            }

            if (CheckCollisionCircleRec(center, ball.radius, enemy) &&
                ball.velocity.x > 0)
            {
                float relative =
                (ball.centerY - (enemy.y + enemy.height/2)) /
                (enemy.height/2);

                if (relative > 1) relative = 1;
                if (relative < -1) relative = -1;

                float angle = relative * MAX_BOUNCE_ANGLE;

                float speed = sqrtf(ball.velocity.x * ball.velocity.x +
                                    ball.velocity.y * ball.velocity.y);

                ball.velocity.x = -speed * cosf(angle);
                ball.velocity.y = speed * sinf(angle);

                ball.centerX = enemy.x - ball.radius;
            }

            if ((ball.centerY - ball.radius) <= TOP_BOUND && ball.velocity.y < 0)
                ball.velocity.y *= -1;

            if ((ball.centerY + ball.radius) >= BOTTOM_BOUND && ball.velocity.y > 0)
                ball.velocity.y *= -1;

            ball.centerX += ball.velocity.x;
            ball.centerY += ball.velocity.y;
        }
        else {
            if (IsKeyDown(KEY_R))
                Reset(&player,&ball,&enemy,&paused,&gameover,&won);
        }

        BeginDrawing();
        ClearBackground(BLACK);

        DrawPlayer(player);
        DrawRectangleRec(enemy,RAYWHITE);
        DrawCircle(ball.centerX,ball.centerY,ball.radius,ball.color);

        if (paused && gameover) {
            if (won) {
                DrawText("YOU WIN!", (800  - MeasureText("YOU WIN!", 40)) / 2, (600 - 40) / 2,40,YELLOW);
                DrawText("Press R to restart", (800  - MeasureText("Press R to restart", 20)) / 2, (600 - 20) / 2 + 25,20, GRAY);
	    }
            else {
                DrawText("YOU LOSE!",(800  - MeasureText("YOU LOSE!", 40)) / 2, (600 - 40) / 2,40,RED);
                DrawText("Press R to restart", (800  - MeasureText("Press R to restart", 20)) / 2, (600 - 20) / 2 + 25,20, GRAY);
	    }
	}

        if (paused && !gameover)
            DrawText("PAUSED", (800  - MeasureText("PAUSED", 40)) / 2, (600 - 40) / 2,40,GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

