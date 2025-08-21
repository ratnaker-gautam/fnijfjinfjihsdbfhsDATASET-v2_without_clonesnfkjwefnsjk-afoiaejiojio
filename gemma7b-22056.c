//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x, y, direction, speed;
} Pacman;

Pacman pacman;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O ");
      } else if (x % 2 == 0 && y % 2 == 0) {
        printf("# ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void move_pacman() {
  switch (pacman.direction) {
    case 0:
      pacman.y--;
      break;
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.y++;
      break;
    case 3:
      pacman.x--;
      break;
  }

  if (pacman.x < 0 || pacman.x >= MAP_SIZE - PACMAN_SIZE) {
    pacman.direction = (pacman.direction + 1) % 4;
  }

  if (pacman.y < 0 || pacman.y >= MAP_SIZE - PACMAN_SIZE) {
    pacman.direction = (pacman.direction + 1) % 4;
  }
}

int main() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 0;
  pacman.speed = 1;

  draw_map();

  while (1) {
    move_pacman();
    draw_map();

    sleep(pacman.speed);
  }

  return 0;
}