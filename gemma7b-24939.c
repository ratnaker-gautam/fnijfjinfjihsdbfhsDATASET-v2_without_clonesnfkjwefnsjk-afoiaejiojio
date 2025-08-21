//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

#define LEFT_BOUND 0
#define RIGHT_BOUND MAX_WIDTH - 1
#define TOP_BOUND 0
#define BOTTOM_BOUND MAX_HEIGHT - 1

typedef struct invader {
  int x, y;
  char direction;
} invader;

invader invaders[5];

void initializeInvaders() {
  for (int i = 0; i < 5; i++) {
    invaders[i].x = LEFT_BOUND + i;
    invaders[i].y = TOP_BOUND;
    invaders[i].direction = 'r';
  }
}

void moveInvaders() {
  for (int i = 0; i < 5; i++) {
    switch (invaders[i].direction) {
      case 'r':
        invaders[i].x++;
        if (invaders[i].x >= RIGHT_BOUND) {
          invaders[i].direction = 'd';
        }
        break;
      case 'l':
        invaders[i].x--;
        if (invaders[i].x <= LEFT_BOUND) {
          invaders[i].direction = 'r';
        }
        break;
    }
  }
}

void drawInvaders() {
  for (int i = 0; i < 5; i++) {
    printf("%c ", invaders[i].x + 1, invaders[i].y + 1);
  }
  printf("\n");
}

int main() {
  initializeInvaders();

  for (int i = 0; i < 10; i++) {
    moveInvaders();
    drawInvaders();
  }

  return 0;
}