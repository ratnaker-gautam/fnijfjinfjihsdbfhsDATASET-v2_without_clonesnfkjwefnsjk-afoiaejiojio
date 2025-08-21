//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x, y;
  int direction;
  int speed;
} Pacman;

Pacman pacman;

void drawMap() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O ");
      } else if (x == 0 || y == 0) {
        printf("# ");
      } else {
        printf(". ");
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
}

void update() {
  movePacman();
  drawMap();
}

int main() {
  pacman.x = MAP_SIZE / 2;
  pacman.y = MAP_SIZE / 2;
  pacman.direction = 0;
  pacman.speed = 1;

  while (1) {
    update();

    if (pacman.x == MAP_SIZE - 1) {
      pacman.direction = 1;
    } else if (pacman.x == 0) {
      pacman.direction = 2;
    } else if (pacman.y == MAP_SIZE - 1) {
      pacman.direction = 3;
    } else if (pacman.y == 0) {
      pacman.direction = 0;
    }
  }

  return 0;
}