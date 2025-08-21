//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define invader_SIZE 3

typedef struct invader {
  int x, y;
  char direction;
} invader;

invader invaders[invader_SIZE];

void initializeInvaders() {
  for (int i = 0; i < invader_SIZE; i++) {
    invaders[i].x = rand() % BOARD_SIZE;
    invaders[i].y = 0;
    invaders[i].direction = 'r';
  }
}

void moveInvaders() {
  for (int i = 0; i < invader_SIZE; i++) {
    switch (invaders[i].direction) {
      case 'r':
        invaders[i].x++;
        break;
      case 'l':
        invaders[i].x--;
        break;
      case 'u':
        invaders[i].y--;
        break;
      case 'd':
        invaders[i].y++;
        break;
    }

    if (invaders[i].x >= BOARD_SIZE - 1) {
      invaders[i].direction = 'l';
    } else if (invaders[i].x <= 0) {
      invaders[i].direction = 'r';
    }

    if (invaders[i].y >= BOARD_SIZE - 1) {
      invaders[i].direction = 'u';
    } else if (invaders[i].y <= 0) {
      invaders[i].direction = 'd';
    }
  }
}

int main() {
  initializeInvaders();
  moveInvaders();

  return 0;
}