//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20

typedef struct Pacman {
  int x, y;
  int direction;
  char symbol;
} Pacman;

Pacman pac;

void initializePacman() {
  pac.x = 10;
  pac.y = 10;
  pac.direction = 1;
  pac.symbol = 'o';
}

void movePacman() {
  switch (pac.direction) {
    case 1:
      pac.x++;
      break;
    case 2:
      pac.y++;
      break;
    case 3:
      pac.x--;
      break;
    case 4:
      pac.y--;
      break;
  }
}

void drawBoard() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pac.x && y == pac.y) {
        printf("%c ", pac.symbol);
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

    if (pac.x == 0 || pac.x == BOARD_SIZE - 1) {
      pac.direction = 2;
    }
    if (pac.y == 0 || pac.y == BOARD_SIZE - 1) {
      pac.direction = 1;
    }

    sleep(1);
  }

  return 0;
}