//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 10
#define SHIP_SIZE 5

typedef struct Ship {
  int x;
  int y;
  int direction;
  int lives;
} Ship;

Ship ships[SHIP_SIZE];

void initializeShips() {
  for (int i = 0; i < SHIP_SIZE; i++) {
    ships[i].x = rand() % GRID_SIZE;
    ships[i].y = rand() % GRID_SIZE;
    ships[i].direction = rand() % 2;
    ships[i].lives = 3;
  }
}

void moveShips() {
  for (int i = 0; i < SHIP_SIZE; i++) {
    switch (ships[i].direction) {
      case 0:
        ships[i].x++;
        break;
      case 1:
        ships[i].x--;
        break;
    }

    if (ships[i].x >= GRID_SIZE || ships[i].x < 0) {
      ships[i].direction = (ships[i].direction + 1) % 2;
    }
  }
}

void shootShips() {
  int shotX = rand() % GRID_SIZE;
  int shotY = rand() % GRID_SIZE;

  for (int i = 0; i < SHIP_SIZE; i++) {
    if (ships[i].x == shotX && ships[i].y == shotY) {
      ships[i].lives--;
    }
  }
}

int main() {
  initializeShips();
  moveShips();
  shootShips();

  return 0;
}