//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x, y;
  int direction;
  int speed;
} Pacman;

Pacman pacman;

void initializePacman() {
  pacman.x = MAP_SIZE / 2;
  pacman.y = MAP_SIZE - 1;
  pacman.direction = 0;
  pacman.speed = 1;
}

void drawPacman() {
  for (int y = pacman.y; y < MAP_SIZE; y++) {
    for (int x = pacman.x; x < MAP_SIZE; x++) {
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
      pacman.y--;
      break;
    case 2:
      pacman.x--;
      break;
    case 3:
      pacman.y++;
      break;
  }

  if (pacman.x < 0 || pacman.x >= MAP_SIZE) {
    pacman.direction = (pacman.direction + 1) % 4;
  }

  if (pacman.y < 0 || pacman.y >= MAP_SIZE) {
    pacman.direction = (pacman.direction + 1) % 4;
  }
}

int main() {
  initializePacman();

  for (int i = 0; i < 100; i++) {
    drawPacman();
    movePacman();
    sleep(0.1);
  }

  return 0;
}