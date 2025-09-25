#ifndef BALL_H
#define BALL_H

#include "raylib.h"

#include "game_state.h"
#include "paddle.h"

typedef struct {
  float radius;
  Vector2 position;
  Vector2 velocity;
  Color color;
  float respawn_timer;
  bool is_active;
} Ball;

void ball_update(Ball *ball, Paddle *left_paddle, Paddle *right_paddle,
                 float window_width, float window_height,
                 GameState *game_state);
void ball_render(Ball *ball);

bool ball_bound_collision_x(float x, float radius, float window_width);
bool ball_bound_collision_y(float y, float radius, float window_height);
bool ball_paddle_collision(Ball *ball, Paddle *paddle);
void ball_reset_position(Ball *ball, Vector2 position);

#endif
