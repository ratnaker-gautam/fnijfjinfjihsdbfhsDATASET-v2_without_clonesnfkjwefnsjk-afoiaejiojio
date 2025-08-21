//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 50
#define MAX_Y 20

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;

void initializePacman() {
  pacman.x = MAX_X / 2;
  pacman.y = MAX_Y - 1;
  pacman.direction = 0;
}

void movePacman() {
  switch (pacman.direction) {
    case 0:
      pacman.x++;
      break;
    case 1:
      pacman.y--;
      break;
    case 2:
      pacman.x--;
      break;
    case 3:
      pacman.y++;
      break;
  }
}

void drawPacman() {
  printf("@" - pacman.x, pacman.y);
}

int main() {
  initializePacman();

  for (int i = 0; i < 100; i++) {
    movePacman();
    drawPacman();
  }

  return 0;
}