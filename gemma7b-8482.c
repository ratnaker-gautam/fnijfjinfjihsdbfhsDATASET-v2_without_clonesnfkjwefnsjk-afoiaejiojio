//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

#define BULLET_SIZE 5
#define SHIP_SIZE 3

typedef struct Ship {
  int x, y;
  int direction;
  int health;
} Ship;

typedef struct Bullet {
  int x, y;
  int direction;
} Bullet;

Ship ship;
Bullet bullets[100];

void initialize() {
  ship.x = SCREEN_WIDTH / 2;
  ship.y = SCREEN_HEIGHT - 1;
  ship.direction = 1;
  ship.health = 3;

  for (int i = 0; i < 100; i++) {
    bullets[i].x = -1;
    bullets[i].y = -1;
    bullets[i].direction = 0;
  }
}

void draw_ship() {
  for (int i = ship.x - SHIP_SIZE / 2; i < ship.x + SHIP_SIZE / 2; i++) {
    for (int j = ship.y; j < ship.y + SHIP_SIZE; j++) {
      printf("%c ", '*');
    }
  }
}

void draw_bullets() {
  for (int i = 0; i < 100; i++) {
    if (bullets[i].x != -1 && bullets[i].y != -1) {
      printf("%c ", bullets[i].x, bullets[i].y);
    }
  }
}

void move_ship() {
  switch (ship.direction) {
    case 1:
      ship.x++;
      break;
    case 2:
      ship.x--;
      break;
    case 3:
      ship.y--;
      break;
    case 4:
      ship.y++;
      break;
  }
}

void shoot_bullet() {
  for (int i = 0; i < 100; i++) {
    if (bullets[i].x == -1 && bullets[i].y == -1) {
      bullets[i].x = ship.x;
      bullets[i].y = ship.y;
      bullets[i].direction = ship.direction;
      break;
    }
  }
}

int main() {
  initialize();

  for (int i = 0; i < 100; i++) {
    move_ship();
    shoot_bullet();
    draw_ship();
    draw_bullets();

    printf("\n");

    if (ship.health == 0) {
      printf("Game Over!");
      break;
    }
  }

  return 0;
}