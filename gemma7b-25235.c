//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 5

#define UP_BOUND 0
#define DOWN_BOUND 3

#define BULLET_SPEED 5
#define SHIP_SPEED 3

typedef struct Ship {
  int x;
  int y;
  int direction;
} Ship;

typedef struct Bullet {
  int x;
  int y;
  int direction;
} Bullet;

Ship ship;
Bullet bullet;

void initialize() {
  ship.x = RIGHT_BOUND / 2;
  ship.y = DOWN_BOUND;
  ship.direction = 1;

  bullet.x = ship.x;
  bullet.y = ship.y - 1;
  bullet.direction = -1;
}

void move_ship() {
  switch (ship.direction) {
    case 1:
      ship.x++;
      break;
    case -1:
      ship.x--;
      break;
  }

  if (ship.x < LEFT_BOUND || ship.x > RIGHT_BOUND) {
    ship.direction *= -1;
  }
}

void move_bullet() {
  switch (bullet.direction) {
    case 1:
      bullet.x++;
      break;
    case -1:
      bullet.x--;
      break;
  }

  if (bullet.x < LEFT_BOUND || bullet.x > RIGHT_BOUND) {
    bullet.direction *= -1;
  }
}

void draw_board() {
  for (int y = UP_BOUND; y <= DOWN_BOUND; y++) {
    for (int x = LEFT_BOUND; x <= RIGHT_BOUND; x++) {
      if (x == ship.x && y == ship.y) {
        printf("S ");
      } else if (x == bullet.x && y == bullet.y) {
        printf("B ");
      } else {
        printf(". ");
      }
    }

    printf("\n");
  }
}

int main() {
  initialize();

  while (1) {
    move_ship();
    move_bullet();
    draw_board();

    if (bullet.x == ship.x && bullet.y == ship.y) {
      printf("Game Over!");
      break;
    }

    sleep(1);
  }

  return 0;
}