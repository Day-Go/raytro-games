#ifndef ASTEROID_H
#define ASTEROID_H

#include "raylib.h"
#include "raymath.h"

enum AsteroidSize { TINY, SMALL, MEDIUM, LARGE, HUGE };

typedef struct {
  Vector2 position;
  Vector2 velocity;
  Vector2 points[12]; // Shape vertices
  int num_points;
  float rotation;
  float angular_velocity;
  enum AsteroidSize size;
} Asteroid;

Asteroid asteroid_create(enum AsteroidSize size, float direction, float speed);
void asteroid_update(Asteroid *asteroids, bool *asteroids_active, float dt);
void asteroid_render(Asteroid *asteroids, bool *asteroids_active);

#endif
