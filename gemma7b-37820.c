//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 20

#define PAC_MAN_SIZE 3

typedef struct Pacman {
  int x, y;
  int direction;
} Pacman;

Pacman pacman;

void draw_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O");
      } else if (x == 0) {
        printf("#");
      } else if (x == MAP_WIDTH - 1) {
        printf("#");
      } else if (y == 0) {
        printf("#");
      } else if (y == MAP_HEIGHT - 1) {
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
      pacman.x--;
      break;
    case 1:
      pacman.y++;
      break;
    case 2:
      pacman.x++;
      break;
    case 3:
      pacman.y--;
      break;
  }
}

void check_boundaries() {
  if (pacman.x < 0) {
    pacman.direction = 2;
  } else if (pacman.x >= MAP_WIDTH - PAC_MAN_SIZE) {
    pacman.direction = 0;
  } else if (pacman.y < 0) {
    pacman.direction = 3;
  } else if (pacman.y >= MAP_HEIGHT - PAC_MAN_SIZE) {
    pacman.direction = 1;
  }
}

int main() {
  pacman.x = 0;
  pacman.y = 0;
  pacman.direction = 0;

  draw_map();

  for (int i = 0; i < 100; i++) {
    move_pacman();
    draw_map();
    check_boundaries();
  }

  return 0;
}