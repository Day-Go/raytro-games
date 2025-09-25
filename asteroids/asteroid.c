#include "stdlib.h"

#include "asteroid.h"
#include "params.h"

Asteroid asteroid_create(enum AsteroidSize size, float direction, float speed) {
  Vector2 asteroid_velocity =
      (Vector2){.x = speed * cos(direction), .y = speed * sin(direction)};

  Vector2 asteroid_position =
      (Vector2){.x = rand() % WINDOW_WIDTH, .y = rand() % WINDOW_HEIGHT};

  Asteroid asteroid =
      (Asteroid){.position = asteroid_position,
                 .velocity = asteroid_velocity,
                 .size = size,
                 .rotation = 0.0f,
                 .angular_velocity = (float)rand() / RAND_MAX * 2.0f - 1.0f};

  // Generate shape based on size
  float base_radius = 10.0f * (size + 1); // Scale by size
  int num_points = 8 + rand() % 5;        // 8-12 points

  for (int i = 0; i < num_points; i++) {
    float angle = (2 * PI * i) / num_points;
    float radius;

    // 30% chance to create concave section
    if ((float)rand() / RAND_MAX < 0.3f) {
      radius = base_radius * (0.2f + 0.3f * ((float)rand() / RAND_MAX));
    } else {
      radius = base_radius * (0.5f + 0.5f * ((float)rand() / RAND_MAX));
    }

    asteroid.points[i].x = cos(angle) * radius;
    asteroid.points[i].y = sin(angle) * radius;
  }
  asteroid.num_points = num_points;

  return asteroid;
}

void asteroid_update(Asteroid *asteroids, bool *asteroids_active, float dt) {
  for (int i = 0; i < MAX_ASTEROIDS; i++) {
    if (asteroids_active[i]) {
      asteroids[i].position.x += asteroids[i].velocity.x * dt;
      asteroids[i].position.y += asteroids[i].velocity.y * dt;
      asteroids[i].rotation += asteroids[i].angular_velocity * dt;

      // Wrap around screen
      if (asteroids[i].position.x < 0)
        asteroids[i].position.x += WINDOW_WIDTH;
      if (asteroids[i].position.x > WINDOW_WIDTH)
        asteroids[i].position.x -= WINDOW_WIDTH;
      if (asteroids[i].position.y < 0)
        asteroids[i].position.y += WINDOW_HEIGHT;
      if (asteroids[i].position.y > WINDOW_HEIGHT)
        asteroids[i].position.y -= WINDOW_HEIGHT;
    }
  }
}

void asteroid_render(Asteroid *asteroids, bool *asteroids_active) {
  for (int i = 0; i < MAX_ASTEROIDS; i++) {
    if (!asteroids_active[i])
      continue;

    Vector2 draw_points[13]; // Max 12 points + 1 to close shape

    for (int j = 0; j < asteroids[i].num_points; j++) {
      // Apply rotation then translate to position
      draw_points[j] = Vector2Add(
          Vector2Rotate(asteroids[i].points[j], asteroids[i].rotation),
          asteroids[i].position);
    }

    // Close the shape
    draw_points[asteroids[i].num_points] = draw_points[0];

    DrawLineStrip(draw_points, asteroids[i].num_points + 1, WHITE);
  }
}
