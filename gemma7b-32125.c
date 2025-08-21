//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20

typedef struct Pacman {
  int x, y;
  int direction;
} Pacman;

Pacman pacman;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("P");
      } else if (x == 0 || y == 0) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void move_pacman() {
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
}

int main() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 0;

  while (1) {
    draw_map();
    move_pacman();

    if (pacman.x == MAP_SIZE - 1 || pacman.x == 0) {
      pacman.direction ^= 2;
    }
    if (pacman.y == MAP_SIZE - 1 || pacman.y == 0) {
      pacman.direction ^= 3;
    }

    sleep(1);
  }

  return 0;
}