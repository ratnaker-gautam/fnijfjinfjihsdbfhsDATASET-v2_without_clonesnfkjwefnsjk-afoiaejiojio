//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  char direction;
} Pacman;

Pacman pacman;

void initializePacman() {
  pacman.x = MAP_SIZE / 2;
  pacman.y = MAP_SIZE - 1;
  pacman.direction = 'r';
}

void drawPacman() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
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
    case 'r':
      pacman.x++;
      break;
    case 'l':
      pacman.x--;
      break;
    case 'u':
      pacman.y--;
      break;
    case 'd':
      pacman.y++;
      break;
  }
}

int main() {
  initializePacman();

  while (1) {
    drawPacman();
    movePacman();

    if (pacman.x == MAP_SIZE - 1) {
      pacman.direction = 'u';
    } else if (pacman.x == 0) {
      pacman.direction = 'r';
    } else if (pacman.y == 0) {
      pacman.direction = 'r';
    } else if (pacman.y == MAP_SIZE - 1) {
      pacman.direction = 'l';
    }

    sleep(0.1);
  }

  return 0;
}