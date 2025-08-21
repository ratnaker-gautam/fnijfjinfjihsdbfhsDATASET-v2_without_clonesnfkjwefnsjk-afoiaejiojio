//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define invader_SIZE 5

typedef struct invader {
  int x;
  int y;
  int direction;
} invader;

invader invaders[invader_SIZE];

void initialize_invaders() {
  for (int i = 0; i < invader_SIZE; i++) {
    invaders[i].x = 0;
    invaders[i].y = GRID_SIZE - 1;
    invaders[i].direction = rand() % 2;
  }
}

void move_invaders() {
  for (int i = 0; i < invader_SIZE; i++) {
    switch (invaders[i].direction) {
      case 0:
        invaders[i].x++;
        break;
      case 1:
        invaders[i].x--;
        break;
    }

    if (invaders[i].x >= GRID_SIZE - 1) {
      invaders[i].direction = 1;
    } else if (invaders[i].x <= 0) {
      invaders[i].direction = 0;
    }

    invaders[i].y--;
  }
}

void draw_invaders() {
  for (int i = 0; i < invader_SIZE; i++) {
    printf("%c ", invaders[i].x + 1);
  }

  printf("\n");
}

int main() {
  initialize_invaders();
  move_invaders();
  draw_invaders();

  return 0;
}