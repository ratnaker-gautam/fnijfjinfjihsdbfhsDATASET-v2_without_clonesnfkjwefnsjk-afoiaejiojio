//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 10
#define PACMAN_SIZE 5
#define FOOD_SIZE 3

typedef struct Pacman {
  int x;
  int y;
  int direction;
  int speed;
} Pacman;

typedef struct Food {
  int x;
  int y;
} Food;

Pacman pacman;
Food food;

void initializeGame() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 0;
  pacman.speed = 2;

  food.x = rand() % BOARD_SIZE;
  food.y = rand() % BOARD_SIZE;
}

void movePacman() {
  switch (pacman.direction) {
    case 0:
      pacman.y--;
      break;
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.y++;
      break;
    case 3:
      pacman.x--;
      break;
  }

  if (pacman.x < 0) {
    pacman.x = 0;
  } else if (pacman.x >= BOARD_SIZE - 1) {
    pacman.x = BOARD_SIZE - 1;
  }

  if (pacman.y < 0) {
    pacman.y = 0;
  } else if (pacman.y >= BOARD_SIZE - 1) {
    pacman.y = BOARD_SIZE - 1;
  }
}

void drawBoard() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O ");
      } else if (x == food.x && y == food.y) {
        printf("F ");
      } else {
        printf(". ");
      }
    }

    printf("\n");
  }
}

int main() {
  initializeGame();

  while (1) {
    movePacman();
    drawBoard();

    if (pacman.x == food.x && pacman.y == food.y) {
      initializeGame();
    }
  }

  return 0;
}