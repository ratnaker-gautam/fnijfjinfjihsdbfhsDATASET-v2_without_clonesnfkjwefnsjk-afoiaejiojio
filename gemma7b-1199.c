//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 5

typedef struct invader {
  int x, y, direction;
} invader;

invader invaders[5] = {{1, 1, 1}, {2, 1, 1}, {3, 1, 1}, {4, 1, 1}, {5, 1, 1}};

void draw_invaders() {
  for (int i = 0; i < 5; i++) {
    printf("X");
  }
  printf("\n");
}

void move_invaders() {
  for (int i = 0; i < 5; i++) {
    switch (invaders[i].direction) {
      case 1:
        invaders[i].x++;
        break;
      case 2:
        invaders[i].x--;
        break;
    }

    if (invaders[i].x < LEFT_BOUND) {
      invaders[i].direction = 2;
    } else if (invaders[i].x > RIGHT_BOUND) {
      invaders[i].direction = 1;
    }
  }
}

int main() {
  int game_over = 0;

  while (!game_over) {
    draw_invaders();
    move_invaders();

    if (invaders[0].y > 5) {
      game_over = 1;
    }
  }

  printf("Game Over!");

  return 0;
}