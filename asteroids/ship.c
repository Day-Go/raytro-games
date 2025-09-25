#include "raylib.h"
#include "raymath.h"

#include "ship.h"

#define internal static
#define local_persist static

Ship ship_init(float window_width, float window_height) {
  ShipShape shape = (ShipShape){
      .front = (Vector2){.x = 15.0f, .y = 0.0f},
      .left = (Vector2){.x = -10.0f, .y = -10.0f},
      .right = (Vector2){.x = -10.0f, .y = 10.0f},
  };

  Ship ship = (Ship){.shape = shape,
                     .position = (Vector2){.x = window_width / 2.0f,
                                           .y = window_height / 2.0f},
                     .velocity = (Vector2){0},
                     .acceleration = (Vector2){0},
                     .rotation = 0.0,
                     .torque = PI,
                     .thrust = 1.0f,
                     .damping = 0.7f,
                     .fire_delay = 0.5f,
                     .fire_cooldown_timer = 0.0f,
                     .respawn_delay = 3.0f,
                     .color = WHITE};

  return ship;
}

void ship_update(Ship *ship, float dt, float window_width,
                 float window_height) {
  ship->fire_cooldown_timer += dt;

  if (IsKeyDown(KEY_W)) {
    ship->acceleration.x += ship->thrust * cos(ship->rotation) * dt;
    ship->acceleration.y += ship->thrust * sin(ship->rotation) * dt;
  }

  if (IsKeyDown(KEY_A))
    ship->rotation += ship->torque * dt;

  if (IsKeyDown(KEY_D))
    ship->rotation -= ship->torque * dt;

  ship->acceleration.x *= ship->damping;
  ship->acceleration.y *= ship->damping;

  ship->velocity.x += ship->acceleration.x;
  ship->velocity.y += ship->acceleration.y;

  ship->position.x += ship->velocity.x;
  ship->position.y += ship->velocity.y;

  ship->position.x = fmodf(ship->position.x + window_width, window_width);
  ship->position.y = fmodf(ship->position.y + window_height, window_height);
}

void ship_render(Ship *ship) {
  DrawTriangleLines(Vector2Add(Vector2Rotate(ship->shape.front, ship->rotation),
                               ship->position),
                    Vector2Add(Vector2Rotate(ship->shape.left, ship->rotation),
                               ship->position),
                    Vector2Add(Vector2Rotate(ship->shape.right, ship->rotation),
                               ship->position),
                    WHITE);
}
