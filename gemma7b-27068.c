//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define PACMAN_SIZE 5
#define FOOD_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

typedef struct Food {
  int x;
  int y;
} Food;

Pacman pacman;
Food food;

void drawBoard() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O");
      } else if (x == food.x && y == food.y) {
        printf("$");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void movePacman() {
  switch (pacman.direction) {
    case 0:
      pacman.x++;
      break;
    case 1:
      pacman.y++;
      break;
    case 2:
      pacman.x--;
      break;
    case 3:
      pacman.y--;
      break;
  }

  if (pacman.x < 0 || pacman.x >= BOARD_SIZE) {
    pacman.direction = (pacman.direction + 1) % 4;
  }

  if (pacman.y < 0 || pacman.y >= BOARD_SIZE) {
    pacman.direction = (pacman.direction + 1) % 4;
  }
}

void placeFood() {
  food.x = rand() % BOARD_SIZE;
  food.y = rand() % BOARD_SIZE;
  while (food.x == pacman.x || food.y == pacman.y) {
    food.x = rand() % BOARD_SIZE;
    food.y = rand() % BOARD_SIZE;
  }
}

int main() {
  srand(time(NULL));

  pacman.x = 0;
  pacman.y = 0;
  pacman.direction = 0;

  food.x = rand() % BOARD_SIZE;
  food.y = rand() % BOARD_SIZE;

  drawBoard();

  while (1) {
    movePacman();
    drawBoard();

    if (pacman.x == food.x && pacman.y == food.y) {
      placeFood();
    }
  }

  return 0;
}