#ifndef BULLET_H
#define BULLET_H

#include "raylib.h"
#include "raymath.h"

#include "ship.h"

typedef struct {
  Vector2 position;
  Vector2 velocity;
  float radius;
} Bullet;

Bullet bullet_create(Ship *ship, float direction);
void bullet_render(Bullet *bullets, bool *bullets_active);
void bullet_update(Bullet *bullets, bool *bullets_active, float dt);

#endif
