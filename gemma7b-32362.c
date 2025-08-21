//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 5

typedef struct invader {
  int x;
  int y;
  int direction;
} invader_t;

invader_t invaders[5] = {
  {LEFT_BOUND, 0, 1},
  {RIGHT_BOUND, 0, -1},
  {LEFT_BOUND, 1, 1},
  {RIGHT_BOUND, 1, -1},
  {LEFT_BOUND, 2, 1}
};

void draw_invaders() {
  for (int i = 0; i < 5; i++) {
    switch (invaders[i].direction) {
      case 1:
        printf("->");
        break;
      case -1:
        printf("<-");
        break;
      default:
        printf(" ");
    }
  }
  printf("\n");
}

void move_invaders() {
  for (int i = 0; i < 5; i++) {
    switch (invaders[i].direction) {
      case 1:
        invaders[i].x++;
        break;
      case -1:
        invaders[i].x--;
        break;
    }
  }
}

void check_boundaries() {
  for (int i = 0; i < 5; i++) {
    if (invaders[i].x < LEFT_BOUND) {
      invaders[i].direction = 1;
    } else if (invaders[i].x > RIGHT_BOUND) {
      invaders[i].direction = -1;
    }
  }
}

int main() {
  while (1) {
    draw_invaders();
    move_invaders();
    check_boundaries();
  }
}