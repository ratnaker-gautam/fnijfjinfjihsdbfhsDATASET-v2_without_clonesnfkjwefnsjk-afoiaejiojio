//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 80

typedef struct invader {
  int x;
  int y;
  int direction;
} Invader;

Invader invaders[5];

void initializeInvaders() {
  for (int i = 0; i < 5; i++) {
    invaders[i].x = LEFT_BOUND + i;
    invaders[i].y = 0;
    invaders[i].direction = 1;
  }
}

void moveInvaders() {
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

    invaders[i].y++;
  }
}

int main() {
  initializeInvaders();

  for (int i = 0; i < 10; i++) {
    moveInvaders();

    for (int j = 0; j < 5; j++) {
      printf("%c ", invaders[j].x);
    }

    printf("\n");
  }

  return 0;
}