//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define PAC_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;

void draw_map(void) {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (pacman.x == x && pacman.y == y) {
        printf("P");
      } else if (x == 0 || x == MAP_SIZE - 1) {
        printf("==");
      } else if (y == 0) {
        printf("||");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 0;

  draw_map();

  // Game loop
  while (1) {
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

    draw_map();

    if (pacman.x == 0 || pacman.x == MAP_SIZE - 1) {
      pacman.direction = (pacman.direction + 1) % 4;
    }

    if (pacman.y == 0) {
      pacman.direction = (pacman.direction + 1) % 4;
    }

    // Pause
    sleep(1);
  }

  return 0;
}