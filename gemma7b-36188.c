//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20

typedef struct Pacman {
  int x;
  int y;
  int direction;
  int speed;
} Pacman;

Pacman pacman;

void initializePacman() {
  pacman.x = 10;
  pacman.y = 10;
  pacman.direction = 0;
  pacman.speed = 2;
}

void drawBoard() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O ");
      } else {
        printf(". ");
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
}

void handleInput() {
  int input = getchar();
  switch (input) {
    case 8:
      pacman.direction = 0;
      break;
    case 9:
      pacman.direction = 1;
      break;
    case 2:
      pacman.direction = 2;
      break;
    case 4:
      pacman.direction = 3;
      break;
  }
}

int main() {
  initializePacman();

  while (1) {
    drawBoard();
    movePacman();
    handleInput();
  }

  return 0;
}