//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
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
    ships[i].x = rand() % BOARD_SIZE;
    ships[i].y = rand() % BOARD_SIZE;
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
      case 2:
        ships[i].y++;
        break;
      case 3:
        ships[i].y--;
        break;
    }

    if (ships[i].x >= BOARD_SIZE) {
      ships[i].direction = 1;
    } else if (ships[i].x <= 0) {
      ships[i].direction = 0;
    }

    if (ships[i].y >= BOARD_SIZE) {
      ships[i].direction = 3;
    } else if (ships[i].y <= 0) {
      ships[i].direction = 2;
    }
  }
}

void checkCollisions() {
  for (int i = 0; i < SHIP_SIZE; i++) {
    for (int j = 0; j < SHIP_SIZE; j++) {
      if (i != j && ships[i].x == ships[j].x && ships[i].y == ships[j].y) {
        ships[i].lives--;
      }
    }
  }
}

void printBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      for (int k = 0; k < SHIP_SIZE; k++) {
        if (ships[k].x == i && ships[k].y == j) {
          printf("* ");
        } else {
          printf("  ");
        }
      }
      printf("\n");
    }
  }
}

int main() {
  initializeShips();
  moveShips();
  checkCollisions();
  printBoard();

  return 0;
}