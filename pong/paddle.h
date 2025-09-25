#ifndef PADDLE_H
#define PADDLE_H

#include "raylib.h"

typedef struct {
  Rectangle rect;
  float width;
  float height;
  Vector2 position;
  Vector2 velocity;
  Vector2 max_velocity;
  Color color;
} Paddle;

void paddle_update(Paddle *paddle, float window_height);
void paddle_render();

bool paddle_bound_collision_x(float x, float paddle_width, float window_width);
bool paddle_bound_collision_y(float y, float paddle_height,
                              float window_height);
void paddle_handle_input(Paddle *paddle, int up_key, int down_key, float speed,
                         float damping);

#endif
