//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x, y;
  char direction;
} Pacman;

Pacman pacman;

void drawMap(void) {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O");
      } else if (x == 0 || x == MAP_SIZE - 1) {
        printf("==");
      } else if (y == 0 || y == MAP_SIZE - 1) {
        printf("||");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void movePacman(void) {
  switch (pacman.direction) {
    case 'w':
      pacman.y--;
      break;
    case 'a':
      pacman.x--;
      break;
    case 's':
      pacman.y++;
      break;
    case 'd':
      pacman.x++;
      break;
  }
}

int main() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 'w';

  while (1) {
    drawMap();
    movePacman();
    sleep(1);
  }

  return 0;
}