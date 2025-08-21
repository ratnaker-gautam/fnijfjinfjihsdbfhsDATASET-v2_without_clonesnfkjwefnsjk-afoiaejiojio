//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50
#define TOP_BOUND 0
#define BOTTOM_BOUND 20

#define SHIP_SIZE 3

typedef struct Ship {
  int x, y, direction, speed;
} Ship;

Ship ships[SHIP_SIZE];

void initializeShips() {
  for (int i = 0; i < SHIP_SIZE; i++) {
    ships[i].x = rand() % (RIGHT_BOUND - LEFT_BOUND + 1) + LEFT_BOUND;
    ships[i].y = rand() % (BOTTOM_BOUND - TOP_BOUND + 1) + TOP_BOUND;
    ships[i].direction = rand() % 2;
    ships[i].speed = rand() % 2 + 1;
  }
}

void moveShips() {
  for (int i = 0; i < SHIP_SIZE; i++) {
    switch (ships[i].direction) {
      case 0:
        ships[i].x -= ships[i].speed;
        break;
      case 1:
        ships[i].x += ships[i].speed;
        break;
    }

    if (ships[i].x < LEFT_BOUND || ships[i].x > RIGHT_BOUND) {
      ships[i].direction *= -1;
    }
  }
}

void drawShips() {
  for (int i = 0; i < SHIP_SIZE; i++) {
    printf("%c", ships[i].x + LEFT_BOUND + 1);
    printf("%c", ships[i].y + TOP_BOUND + 1);
  }
}

int main() {
  initializeShips();
  moveShips();
  drawShips();

  return 0;
}