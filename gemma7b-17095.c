//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

typedef struct Pacman {
  int x;
  int y;
  int dir;
} Pacman;

Pacman pacman;

void drawMap() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O ");
      } else if (x == 0 || y == 0) {
        printf("W ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void movePacman() {
  switch (pacman.dir) {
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
    pacman.dir = 2;
  } else if (pacman.x <= 0) {
    pacman.dir = 0;
  }

  if (pacman.y >= MAP_HEIGHT - 1) {
    pacman.dir = 3;
  } else if (pacman.y <= 0) {
    pacman.dir = 1;
  }
}

int main() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.dir = 0;

  srand(time(NULL));

  while (1) {
    drawMap();
    movePacman();
    sleep(0.1);
  }

  return 0;
}