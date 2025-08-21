//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

#define SHIP_WIDTH 3
#define SHIP_HEIGHT 5

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 2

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

void initializeGame() {
  ship.x = MAX_WIDTH / 2;
  ship.y = MAX_HEIGHT - SHIP_HEIGHT;
  ship.direction = 0;

  bullet.x = ship.x;
  bullet.y = ship.y - BULLET_HEIGHT;
  bullet.direction = 1;
}

void moveShip() {
  switch (ship.direction) {
    case 0:
      ship.x--;
      break;
    case 1:
      ship.x++;
      break;
    case 2:
      ship.y--;
      break;
    case 3:
      ship.y++;
      break;
  }
}

void moveBullet() {
  switch (bullet.direction) {
    case 0:
      bullet.x--;
      break;
    case 1:
      bullet.x++;
      break;
    case 2:
      bullet.y--;
      break;
  }
}

void drawGame() {
  for (int y = 0; y < MAX_HEIGHT; y++) {
    for (int x = 0; x < MAX_WIDTH; x++) {
      if (x == ship.x && y == ship.y) {
        printf("S");
      } else if (x == bullet.x && y == bullet.y) {
        printf("B");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  initializeGame();

  for (int i = 0; i < 100; i++) {
    moveShip();
    moveBullet();
    drawGame();
  }

  return 0;
}