#include "paddle.h"
#include "raymath.h"

void paddle_update(Paddle *paddle, float window_height) {
  bool paddle_is_colliding_y = paddle_bound_collision_y(
      paddle->rect.y, paddle->rect.height, window_height);

  if (paddle_is_colliding_y) {
    paddle->velocity.y = -paddle->velocity.y * 0.5;
  }

  paddle->rect.x += paddle->velocity.x;
  paddle->rect.y += paddle->velocity.y;
}

bool paddle_bound_collision_x(float x, float paddle_width, float window_width) {
  return (x < 0) || (x > window_width - paddle_width);
}

bool paddle_bound_collision_y(float y, float paddle_height,
                              float window_height) {
  return (y < 0) || (y > window_height - paddle_height);
}

void paddle_handle_input(Paddle *paddle, int up_key, int down_key, float speed,
                         float damping) {
  if (IsKeyDown(up_key)) {
    paddle->velocity.y -= speed;
  } else if (IsKeyDown(down_key)) {
    paddle->velocity.y += speed;
  } else {
    paddle->velocity.y *= damping;
  }

  paddle->velocity.y = Clamp(paddle->velocity.y, -paddle->max_velocity.y,
                             paddle->max_velocity.y);
}
