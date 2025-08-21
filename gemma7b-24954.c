//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20

typedef struct Pacman {
  int x, y;
  int direction;
} Pacman;

Pacman pacman;

void initializePacman() {
  pacman.x = 0;
  pacman.y = 0;
  pacman.direction = 0;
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

int main() {
  initializePacman();

  while (1) {
    movePacman();
    drawBoard();

    if (pacman.x >= BOARD_SIZE - 1 || pacman.x <= 0) {
      pacman.direction = (pacman.direction + 1) % 4;
    }
    if (pacman.y >= BOARD_SIZE - 1 || pacman.y <= 0) {
      pacman.direction = (pacman.direction + 1) % 4;
    }

    sleep(1);
  }

  return 0;
}