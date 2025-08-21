//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 10

#define SHIP_WIDTH 3
#define SHIP_HEIGHT 5

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 1

#define BULLET_SPEED 5

typedef struct Ship {
  int x;
  int y;
  int health;
} Ship;

typedef struct Bullet {
  int x;
  int y;
  int direction;
} Bullet;

Ship ship;
Bullet bullets[100];

void initialize() {
  ship.x = RIGHT_BOUND / 2;
  ship.y = SHIP_HEIGHT - 1;
  ship.health = 3;

  for (int i = 0; i < 100; i++) {
    bullets[i].x = -1;
    bullets[i].y = -1;
    bullets[i].direction = 0;
  }
}

void draw() {
  for (int y = 0; y < SHIP_HEIGHT; y++) {
    for (int x = 0; x < RIGHT_BOUND; x++) {
      if (x == ship.x && y == ship.y) {
        printf("S");
      } else if (bullets[0].x == x && bullets[0].y == y) {
        printf("B");
      } else {
        printf(".");
      }
    }

    printf("\n");
  }
}

void update() {
  // Move ship
  if (ship.x < LEFT_BOUND) {
    ship.x = LEFT_BOUND;
  } else if (ship.x > RIGHT_BOUND - SHIP_WIDTH) {
    ship.x = RIGHT_BOUND - SHIP_WIDTH;
  }

  // Fire bullet
  if (bullets[0].x == -1) {
    bullets[0].x = ship.x;
    bullets[0].y = ship.y;
    bullets[0].direction = 1;
  }

  // Move bullets
  for (int i = 0; i < 100; i++) {
    if (bullets[i].x != -1) {
      switch (bullets[i].direction) {
        case 1:
          bullets[i].x++;
          break;
        case 2:
          bullets[i].x--;
          break;
        case 3:
          bullets[i].y--;
          break;
        case 4:
          bullets[i].y++;
          break;
      }

      if (bullets[i].x < LEFT_BOUND || bullets[i].x > RIGHT_BOUND) {
        bullets[i].x = -1;
      }

      if (bullets[i].y < 0) {
        bullets[i].y = 0;
      }
    }
  }
}

int main() {
  initialize();

  while (1) {
    draw();
    update();

    // Sleep for a bit
    sleep(0.1);
  }

  return 0;
}