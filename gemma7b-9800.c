//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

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
  pacman.direction = RIGHT;
  pacman.speed = 1;
}

void movePacman() {
  switch (pacman.direction) {
    case LEFT:
      pacman.x--;
      break;
    case RIGHT:
      pacman.x++;
      break;
    case UP:
      pacman.y--;
      break;
    case DOWN:
      pacman.y++;
      break;
  }

  if (pacman.x < 0) {
    pacman.direction = RIGHT;
  } else if (pacman.x >= MAP_SIZE - 1) {
    pacman.direction = LEFT;
  }

  if (pacman.y < 0) {
    pacman.direction = UP;
  } else if (pacman.y >= MAP_SIZE - 1) {
    pacman.direction = DOWN;
  }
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

int main() {
  initializePacman();

  for (int i = 0; i < 100; i++) {
    movePacman();
    drawPacman();
  }

  return 0;
}