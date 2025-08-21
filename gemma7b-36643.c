//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50

#define BULLET_SPEED 5
#define SHIP_SPEED 3

typedef struct Ship {
  int x;
  int y;
  int direction;
} Ship;

void drawShip(Ship *ship) {
  int x = ship->x;
  int y = ship->y;

  printf("(");
  for (int i = x - 1; i <= x + 1; i++) {
    printf("%c ", '*');
  }
  printf(")\n");
  printf("(");
  for (int i = y - 1; i <= y + 1; i++) {
    printf("%c ", '*');
  }
  printf(")\n");
}

void moveShip(Ship *ship) {
  switch (ship->direction) {
    case 0:
      ship->x++;
      break;
    case 1:
      ship->x--;
      break;
    case 2:
      ship->y++;
      break;
    case 3:
      ship->y--;
      break;
  }

  if (ship->x < LEFT_BOUND || ship->x > RIGHT_BOUND) {
    ship->direction = (ship->direction + 1) % 4;
  }

  if (ship->y < 0 || ship->y > 10) {
    ship->direction = (ship->direction + 1) % 4;
  }
}

void shoot(Ship *ship) {
  printf("Shot! x: %d, y: %d\n", ship->x, ship->y);
  ship->direction = -1;
}

int main() {
  srand(time(NULL));

  Ship ship;
  ship.x = RIGHT_BOUND / 2;
  ship.y = 0;
  ship.direction = 0;

  int bullets[100];
  int bulletIndex = 0;

  for (int i = 0; i < 100; i++) {
    bullets[i] = -1;
  }

  int gameRunning = 1;

  while (gameRunning) {
    system("clear");

    drawShip(&ship);

    for (int i = 0; i < bulletIndex; i++) {
      printf("O ");
    }

    printf("\n");

    moveShip(&ship);

    if (ship.direction == -1) {
      bullets[bulletIndex++] = ship.x;
      bullets[bulletIndex++] = ship.y;
    }

    if (bulletIndex > 0) {
      for (int i = 0; i < bulletIndex; i++) {
        if (bullets[i] == ship.x && bullets[i] == ship.y) {
          gameRunning = 0;
          printf("Game Over!\n");
        }
      }
    }

    if (ship.direction != -1) {
      sleep(0.1);
    }
  }

  return 0;
}