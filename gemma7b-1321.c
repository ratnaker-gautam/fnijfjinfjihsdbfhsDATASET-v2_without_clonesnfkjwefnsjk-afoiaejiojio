//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int dx;
  int dy;
} Pacman;

Pacman pacman;

void initializePacman() {
  pacman.x = MAP_SIZE / 2;
  pacman.y = MAP_SIZE / 2;
  pacman.dx = 1;
  pacman.dy = 0;
}

void drawPacman() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("o ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void movePacman() {
  pacman.x += pacman.dx;
  pacman.y += pacman.dy;

  if (pacman.x >= MAP_SIZE - PAC_MAN_SIZE || pacman.x < 0) {
    pacman.dx *= -1;
  }

  if (pacman.y >= MAP_SIZE - PAC_MAN_SIZE || pacman.y < 0) {
    pacman.dy *= -1;
  }
}

int main() {
  initializePacman();

  for (int i = 0; i < 1000; i++) {
    drawPacman();
    movePacman();
  }

  return 0;
}