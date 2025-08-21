//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (pacman.x == x && pacman.y == y) {
        printf("P ");
      } else if (x == 0 || y == 0) {
        printf("W ");
      } else {
        printf("  ");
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
  pacman.x = MAP_SIZE / 2;
  pacman.y = MAP_SIZE / 2;
  pacman.direction = 0;

  srand(time(NULL));

  while (1) {
    draw_map();
    move_pacman();

    if (pacman.x == 0 || pacman.x == MAP_SIZE - 1) {
      pacman.direction = (pacman.direction + 1) % 4;
    }
    if (pacman.y == 0 || pacman.y == MAP_SIZE - 1) {
      pacman.direction = (pacman.direction + 1) % 4;
    }

    sleep(1);
  }

  return 0;
}