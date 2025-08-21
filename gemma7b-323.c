//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

typedef struct SpaceInvader {
  int x;
  int y;
  int direction;
  int speed;
} SpaceInvader;

SpaceInvader invaders[MAX_WIDTH * MAX_HEIGHT];

void initializeInvaders() {
  for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
    invaders[i].x = -1;
    invaders[i].y = -1;
    invaders[i].direction = 0;
    invaders[i].speed = 1;
  }
}

void drawInvaders() {
  for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
    if (invaders[i].x != -1 && invaders[i].y != -1) {
      printf("%c", invaders[i].direction == 0 ? ' ' : '#');
    } else {
      printf(".");
    }
  }
  printf("\n");
}

void moveInvaders() {
  for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
    switch (invaders[i].direction) {
      case 0:
        invaders[i].x++;
        break;
      case 1:
        invaders[i].x--;
        break;
      case 2:
        invaders[i].y--;
        break;
      case 3:
        invaders[i].y++;
        break;
    }

    if (invaders[i].x == MAX_WIDTH - 1) {
      invaders[i].direction = 1;
    } else if (invaders[i].x == 0) {
      invaders[i].direction = 0;
    }

    if (invaders[i].y == MAX_HEIGHT - 1) {
      invaders[i].direction = 3;
    } else if (invaders[i].y == 0) {
      invaders[i].direction = 2;
    }
  }
}

int main() {
  initializeInvaders();

  for (int i = 0; i < 10; i++) {
    drawInvaders();
    moveInvaders();
  }

  return 0;
}