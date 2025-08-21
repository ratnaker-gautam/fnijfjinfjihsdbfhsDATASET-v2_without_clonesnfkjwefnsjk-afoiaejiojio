//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT 0
#define RIGHT 1

typedef struct invader {
  int x, y;
  char direction;
} Invader;

Invader invaders[5];

void initialize_invaders() {
  for (int i = 0; i < 5; i++) {
    invaders[i].x = 0;
    invaders[i].y = 0;
    invaders[i].direction = RIGHT;
  }
}

void move_invaders() {
  for (int i = 0; i < 5; i++) {
    switch (invaders[i].direction) {
      case LEFT:
        invaders[i].x--;
        break;
      case RIGHT:
        invaders[i].x++;
        break;
    }
  }
}

void draw_invaders() {
  for (int i = 0; i < 5; i++) {
    printf("(%d, %d) ", invaders[i].x, invaders[i].y);
  }
  printf("\n");
}

int main() {
  initialize_invaders();

  while (1) {
    move_invaders();
    draw_invaders();

    if (invaders[0].x == 10) {
      invaders[0].direction = LEFT;
    } else if (invaders[0].x == -1) {
      invaders[0].direction = RIGHT;
    }

    sleep(1);
  }

  return 0;
}