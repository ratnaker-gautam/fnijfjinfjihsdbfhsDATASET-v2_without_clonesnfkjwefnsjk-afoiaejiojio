//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;

void initializePacman(Pacman *pacman) {
  pacman->x = 0;
  pacman->y = 0;
  pacman->direction = 0;
}

void drawMap() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O");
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

  if (pacman.x >= MAP_WIDTH - 1) {
    pacman.direction = 2;
  } else if (pacman.x <= 0) {
    pacman.direction = 0;
  }

  if (pacman.y >= MAP_HEIGHT - 1) {
    pacman.direction = 3;
  } else if (pacman.y <= 0) {
    pacman.direction = 1;
  }
}

int main() {
  initializePacman(&pacman);

  while (1) {
    drawMap();
    movePacman();
    sleep(0.1);
  }

  return 0;
}