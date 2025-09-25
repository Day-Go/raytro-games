#include "raylib.h"

#include "ball.h"

void ball_update(Ball *ball, Paddle *left_paddle, Paddle *right_paddle,
                 float window_width, float window_height,
                 GameState *game_state) {
  if (!ball->is_active) {
    ball->respawn_timer -= GetFrameTime();
    if (ball->respawn_timer <= 0) {
      ball->velocity.x = -ball->velocity.x;
      ball->is_active = true;
    }
  } else {
    bool ball_is_colliding_y =
        ball_bound_collision_y(ball->position.y, ball->radius, window_height);
    bool ball_is_colliding_x =
        ball_bound_collision_x(ball->position.x, ball->radius, window_width);

    if (ball_is_colliding_x) {
      if (ball->position.x < window_width / 2.0f) {
        game_state->score_p2 += 1;
      } else {
        game_state->score_p1 += 1;
      }

      ball_reset_position(
          ball, (Vector2){.x = window_width / 2.0f, .y = window_height / 2.0f});
      ball->is_active = false;
      ball->respawn_timer = 2.0f;
    }

    if (ball_is_colliding_y) {
      ball->velocity.y = -ball->velocity.y;
    }

    if (ball_paddle_collision(ball, left_paddle) &&
        ball->position.x > (left_paddle->rect.x + left_paddle->rect.width)) {
      ball->velocity.x = -ball->velocity.x;
    }

    if (ball_paddle_collision(ball, right_paddle) &&
        ball->position.x < right_paddle->rect.x) {
      ball->velocity.x = -ball->velocity.x;
    }

    ball->position.x += ball->velocity.x;
    ball->position.y += ball->velocity.y;
  }
}

bool ball_bound_collision_x(float x, float radius, float window_width) {
  return (x < radius) || (x > window_width - radius);
}

bool ball_bound_collision_y(float y, float radius, float window_height) {
  return (y < radius) || (y > window_height - radius);
}

bool ball_paddle_collision(Ball *ball, Paddle *paddle) {
  return CheckCollisionCircleRec(ball->position, ball->radius, paddle->rect);
}

void ball_reset_position(Ball *ball, Vector2 position) {
  ball->position = position;
}
