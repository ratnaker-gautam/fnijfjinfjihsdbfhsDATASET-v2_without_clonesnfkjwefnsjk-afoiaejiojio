//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20

typedef struct Pacman {
  int x, y;
  int direction;
  int speed;
} Pacman;

Pacman pacman;

void initializePacman() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 1;
  pacman.speed = 1;
}

void movePacman() {
  switch (pacman.direction) {
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.y--;
      break;
    case 3:
      pacman.x--;
      break;
    case 4:
      pacman.y++;
      break;
  }

  if (pacman.x >= MAP_SIZE - 1) {
    pacman.direction = 2;
  }
  if (pacman.x <= 0) {
    pacman.direction = 3;
  }
  if (pacman.y >= MAP_SIZE - 1) {
    pacman.direction = 4;
  }
  if (pacman.y <= 0) {
    pacman.direction = 1;
  }
}

void drawPacman() {
  printf(" ");
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("o");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  initializePacman();

  for (int i = 0; i < 100; i++) {
    movePacman();
    drawPacman();
  }

  return 0;
}