#ifndef SHIP_H
#define SHIP_H

#include "raylib.h"

// Ship is rendered as two overlapping triangle
typedef struct {
  Vector2 front;
  Vector2 left;
  Vector2 right;
} ShipShape;

typedef struct {
  ShipShape shape;
  Vector2 position;
  Vector2 velocity;
  Vector2 acceleration;
  float rotation; // radians
  float torque;   // radians/s
  float thrust;
  float damping;
  float fire_delay;
  float fire_cooldown_timer;
  float respawn_delay;
  Color color;
} Ship;

Ship ship_init(float window_width, float window_height);
void ship_update(Ship *ship, float dt, float window_width, float window_height);
void ship_render(Ship *ship);

#endif
