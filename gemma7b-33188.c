//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50

typedef struct invader {
  int x;
  int y;
  int direction;
} invader;

invader invaders[5];

void initialize_invaders() {
  for (int i = 0; i < 5; i++) {
    invaders[i].x = LEFT_BOUND + i;
    invaders[i].y = 0;
    invaders[i].direction = 1;
  }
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

    if (invaders[i].x < LEFT_BOUND || invaders[i].x > RIGHT_BOUND) {
      invaders[i].direction *= -1;
    }
  }
}

void draw_invaders() {
  for (int i = 0; i < 5; i++) {
    printf("o ");
  }
  printf("\n");
}

int main() {
  initialize_invaders();

  while (1) {
    move_invaders();
    draw_invaders();

    if (invaders[0].y > 20) {
      break;
    }
  }

  return 0;
}