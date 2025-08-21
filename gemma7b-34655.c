//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 20
#define PACMAN_SIZE 5
#define FOOD_SIZE 2

typedef struct Pacman {
  int x, y;
  int direction;
} Pacman;

typedef struct Food {
  int x, y;
} Food;

Pacman pacman;
Food food;

void initialize() {
  pacman.x = BOARD_SIZE / 2;
  pacman.y = BOARD_SIZE / 2;
  pacman.direction = 0;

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

  if (pacman.x < 0) pacman.x = 0;
  if (pacman.x >= BOARD_SIZE) pacman.x = BOARD_SIZE - 1;
  if (pacman.y < 0) pacman.y = 0;
  if (pacman.y >= BOARD_SIZE) pacman.y = BOARD_SIZE - 1;
}

void drawBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (i == pacman.x && j == pacman.y) {
        printf("O ");
      } else if (i == food.x && j == food.y) {
        printf("* ");
      } else {
        printf(". ");
      }
    }

    printf("\n");
  }
}

int main() {
  initialize();

  for (int i = 0; i < 1000; i++) {
    movePacman();
    drawBoard();
  }

  return 0;
}