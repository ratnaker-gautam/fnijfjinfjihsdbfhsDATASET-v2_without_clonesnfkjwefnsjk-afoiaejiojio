//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define BULLET_SIZE 5

typedef struct invader {
  int x;
  int y;
  int direction;
} Invader;

Invader invaders[GRID_SIZE];

void initialize_invaders() {
  for (int i = 0; i < GRID_SIZE; i++) {
    invaders[i].x = -1;
    invaders[i].y = -1;
    invaders[i].direction = 0;
  }
}

void move_invaders() {
  for (int i = 0; i < GRID_SIZE; i++) {
    switch (invaders[i].direction) {
      case 0:
        invaders[i].x++;
        break;
      case 1:
        invaders[i].x--;
        break;
      case 2:
        invaders[i].y++;
        break;
      case 3:
        invaders[i].y--;
        break;
    }
  }
}

void draw_invaders() {
  for (int i = 0; i < GRID_SIZE; i++) {
    if (invaders[i].x >= 0 && invaders[i].x < BULLET_SIZE && invaders[i].y >= 0 && invaders[i].y < GRID_SIZE) {
      printf("%c", invaders[i].direction + 48);
    } else {
      printf(" ");
    }
  }
  printf("\n");
}

int main() {
  initialize_invaders();
  move_invaders();
  draw_invaders();

  return 0;
}