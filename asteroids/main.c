#include "raylib.h"
#include <stdlib.h>

#include "asteroid.h"
#include "bullet.h"
#include "params.h"
#include "ship.h"

Bullet bullets[MAX_BULLETS];
bool bullets_active[MAX_BULLETS];

Asteroid asteroids[MAX_ASTEROIDS];
bool asteroids_active[MAX_ASTEROIDS];
float asteroid_spawn_timer = 0.0f;

int main(void) {
  InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Asteroids");
  SetTargetFPS(FRAME_RATE);

  Ship ship = ship_init(WINDOW_WIDTH, WINDOW_HEIGHT);

  while (!WindowShouldClose()) {
    float dt = GetFrameTime();

    // Spawn asteroid every 2 seconds
    asteroid_spawn_timer += dt;
    if (asteroid_spawn_timer > 2.0f) {
      for (int i = 0; i < MAX_ASTEROIDS; i++) {
        if (!asteroids_active[i]) {
          float random_dir = ((float)rand() / RAND_MAX) * 2 * PI;
          asteroids[i] = asteroid_create(LARGE, random_dir, 50.0f);
          asteroids_active[i] = true;
          asteroid_spawn_timer = 0.0f;
          break;
        }
      }
    }

    ship_update(&ship, dt, WINDOW_WIDTH, WINDOW_HEIGHT);
    bullet_update(bullets, bullets_active, dt);
    asteroid_update(asteroids, asteroids_active, dt);

    if (IsKeyDown(KEY_SPACE) && (ship.fire_cooldown_timer > ship.fire_delay)) {
      Bullet new_bullet = bullet_create(&ship, ship.rotation);
      for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets_active[i]) {
          bullets_active[i] = true;
          bullets[i] = new_bullet;
          break;
        }
      }
      ship.fire_cooldown_timer = 0.0f;
    }

    BeginDrawing();
    ClearBackground(BLACK);

    asteroid_render(asteroids, asteroids_active);
    bullet_render(bullets, bullets_active);
    ship_render(&ship);
    EndDrawing();
  }
  return 0;
}
