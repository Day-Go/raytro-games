#include "raylib.h"
#include "raymath.h"

#include "bullet.h"
#include "params.h"

void bullet_render(Bullet *bullets, bool *bullets_active) {
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (bullets_active[i]) {
      DrawCircleLines(bullets[i].position.x, bullets[i].position.y,
                      bullets[i].radius, WHITE);
    }
  }
}

void bullet_update(Bullet *bullets, bool *bullets_active, float dt) {
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (bullets_active[i]) {
      if (bullets[i].position.x < 0 || bullets[i].position.x > WINDOW_WIDTH ||
          bullets[i].position.y < 0 || bullets[i].position.y > WINDOW_HEIGHT) {
        bullets_active[i] = false;
      }
      bullets[i].position.x += bullets[i].velocity.x;
      bullets[i].position.y += bullets[i].velocity.y;
    }
  }
}

Bullet bullet_create(Ship *ship, float direction) {
  Vector2 bullet_position = Vector2Zero();
  bullet_position.x += ship->position.x + 10.0f * cos(direction);
  bullet_position.y += ship->position.y + 10.0f * sin(direction);

  Vector2 bullet_velocity = Vector2Zero();
  bullet_velocity.x = cos(direction) * 3.0f + ship->velocity.x;
  bullet_velocity.y = sin(direction) * 3.0f + ship->velocity.y;

  Bullet bullet = (Bullet){
      .position = bullet_position,
      .velocity = bullet_velocity,
      .radius = 4.0f,
  };

  return bullet;
}
