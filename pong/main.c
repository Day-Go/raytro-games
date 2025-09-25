#include "raylib.h"

#include "ball.h"
#include "drawing.h"
#include "game_state.h"
#include "paddle.h"
#include "params.h"

const char *TITLE = "Pong";

GameState game_state = {.score_p1 = 0, .score_p2 = 0};

float paddle_speed = 0.2f;
float paddle_damping = 0.99f;

int main(void) {
  InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, TITLE);
  SetTargetFPS(60);

  Paddle left_paddle = (Paddle){.rect = (Rectangle){.x = 50,
                                                    .y = WINDOW_HEIGHT / 2.0f,
                                                    .width = 15.0f,
                                                    .height = 100.0f},
                                .velocity = {.x = 0.0f, .y = 0.0f},
                                .max_velocity = {.x = 0.0f, .y = 10.0f},
                                .color = DARKGRAY};

  Paddle right_paddle = (Paddle){.rect = (Rectangle){.x = 750.0f,
                                                     .y = WINDOW_HEIGHT / 2.0f,
                                                     .width = 15.0f,
                                                     .height = 100.0f},
                                 .velocity = {.x = 0.0f, .y = 0.0f},
                                 .max_velocity = {.x = 0.0f, .y = 10.0f},
                                 .color = DARKBROWN};

  Ball ball =
      (Ball){.radius = 10.0f,
             .position = {.x = WINDOW_WIDTH / 2.0f, .y = WINDOW_HEIGHT / 2.0f},
             .velocity = {.x = 5.0f, .y = 5.0f},
             .color = ORANGE,
             .respawn_timer = 0.0f,
             .is_active = true};

  while (!WindowShouldClose()) {
    // Input handling
    paddle_handle_input(&left_paddle, KEY_W, KEY_S, paddle_speed,
                        paddle_damping);
    paddle_handle_input(&right_paddle, KEY_UP, KEY_DOWN, paddle_speed,
                        paddle_damping);

    // Logic
    ball_update(&ball, &left_paddle, &right_paddle, WINDOW_WIDTH, WINDOW_HEIGHT,
                &game_state);
    paddle_update(&left_paddle, WINDOW_HEIGHT);
    paddle_update(&right_paddle, WINDOW_HEIGHT);

    // Rendering
    BeginDrawing();
    ClearBackground(WHITE);

    DrawDottedLine(WINDOW_WIDTH / 2.0f, 0.0f, WINDOW_WIDTH / 2.0f,
                   WINDOW_HEIGHT, 20, 30, BLACK);
    DrawText(TextFormat("%d", game_state.score_p1), (WINDOW_WIDTH / 2.0f) - 50,
             (WINDOW_HEIGHT / 24.0f), 32, LIGHTGRAY);
    DrawText(TextFormat("%d", game_state.score_p2), (WINDOW_WIDTH / 2.0f) + 28,
             (WINDOW_HEIGHT / 24.0f), 32, LIGHTGRAY);
    DrawRectangleRounded(left_paddle.rect, 5.0f, 5, BLACK);
    DrawRectangleRounded(right_paddle.rect, 5.0f, 5, BLACK);

    DrawCircle(ball.position.x, ball.position.y, ball.radius, ball.color);
    EndDrawing();
  }

  return 0;
}
