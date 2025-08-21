//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define PACMAN_SIZE 3

typedef struct Pacman {
  int x, y;
  char direction;
} Pacman;

void drawBoard(Pacman pac) {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pac.x && y == pac.y) {
        printf("O");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void movePacman(Pacman *pac) {
  switch (pac->direction) {
    case 'w':
      pac->y--;
      break;
    case 'a':
      pac->x--;
      break;
    case 's':
      pac->y++;
      break;
    case 'd':
      pac->x++;
      break;
  }

  if (pac->x < 0) {
    pac->x = 0;
  } else if (pac->x >= BOARD_SIZE - 1) {
    pac->x = BOARD_SIZE - 1;
  }

  if (pac->y < 0) {
    pac->y = 0;
  } else if (pac->y >= BOARD_SIZE - 1) {
    pac->y = BOARD_SIZE - 1;
  }
}

int main() {
  Pacman pac;
  pac.x = 2;
  pac.y = 2;
  pac.direction = 'a';

  drawBoard(pac);

  movePacman(&pac);

  drawBoard(pac);

  return 0;
}