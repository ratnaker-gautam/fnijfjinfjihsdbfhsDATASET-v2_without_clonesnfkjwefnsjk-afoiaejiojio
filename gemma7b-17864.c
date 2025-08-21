//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20

typedef struct Pacman {
  int x, y;
  int dx, dy;
} Pacman;

Pacman pac1, pac2;

void initialize() {
  pac1.x = pac2.x = MAP_SIZE / 2;
  pac1.y = pac2.y = MAP_SIZE - 1;
  pac1.dx = pac2.dx = 1;
  pac1.dy = pac2.dy = -1;
}

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pac1.x && y == pac1.y) {
        printf("P");
      } else if (x == pac2.x && y == pac2.y) {
        printf("O");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void move_pacman(Pacman *p) {
  p->x += p->dx;
  p->y -= p->dy;

  if (p->x >= MAP_SIZE - 1) {
    p->dx = -1;
  } else if (p->x <= 0) {
    p->dx = 1;
  }

  if (p->y <= 0) {
    p->dy = 1;
  } else if (p->y >= MAP_SIZE - 1) {
    p->dy = -1;
  }
}

int main() {
  initialize();

  while (1) {
    draw_map();

    move_pacman(&pac1);
    move_pacman(&pac2);

    if (pac1.x == pac2.x && pac1.y == pac2.y) {
      printf("Game Over!");
      break;
    }

    sleep(1);
  }

  return 0;
}