//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5

typedef struct Pacman {
  int x, y;
  int dx, dy;
} Pacman;

Pacman pacman;

void draw_map() {
  for (int x = 0; x < MAP_SIZE; x++) {
    for (int y = 0; y < MAP_SIZE; y++) {
      if (pacman.x == x && pacman.y == y) {
        printf("O ");
      } else if (x == 0 || y == 0 || x == MAP_SIZE - 1 || y == MAP_SIZE - 1) {
        printf("# ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void move_pacman() {
  pacman.x += pacman.dx;
  pacman.y += pacman.dy;

  if (pacman.x < 0 || pacman.x >= MAP_SIZE) {
    pacman.dx *= -1;
  }

  if (pacman.y < 0 || pacman.y >= MAP_SIZE) {
    pacman.dy *= -1;
  }
}

int main() {
  pacman.x = MAP_SIZE / 2;
  pacman.y = MAP_SIZE / 2;
  pacman.dx = 1;
  pacman.dy = 0;

  draw_map();
  move_pacman();
  draw_map();

  return 0;
}