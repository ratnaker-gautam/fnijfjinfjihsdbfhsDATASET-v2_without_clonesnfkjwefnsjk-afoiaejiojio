//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 10

#define SHIP_SIZE 3

typedef struct Ship {
  int x, y;
  int direction;
  int lives;
} Ship;

Ship ships[SHIP_SIZE];

void initializeShips() {
  for (int i = 0; i < SHIP_SIZE; i++) {
    ships[i].x = rand() % RIGHT_BOUND;
    ships[i].y = 0;
    ships[i].direction = rand() % 2;
    ships[i].lives = 3;
  }
}

void moveShips() {
  for (int i = 0; i < SHIP_SIZE; i++) {
    switch (ships[i].direction) {
      case 0:
        ships[i].x--;
        break;
      case 1:
        ships[i].x++;
        break;
    }

    if (ships[i].x < LEFT_BOUND || ships[i].x > RIGHT_BOUND) {
      ships[i].direction = (ships[i].direction + 1) % 2;
    }
  }
}

void drawShips() {
  for (int i = 0; i < SHIP_SIZE; i++) {
    for (int j = 0; j < ships[i].lives; j++) {
      printf("%c ", '*');
    }
    printf("  ");
  }
  printf("\n");
}

int main() {
  initializeShips();

  for (int i = 0; i < 10; i++) {
    moveShips();
    drawShips();
  }

  return 0;
}