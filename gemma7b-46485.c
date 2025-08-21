//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

typedef struct invader {
  int x, y, direction, speed;
} Invader;

Invader invaders[MAX_WIDTH * MAX_HEIGHT];

void initializeInvaders() {
  for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
    invaders[i].x = -1;
    invaders[i].y = -1;
    invaders[i].direction = 0;
    invaders[i].speed = 0;
  }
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
        invaders[i].y++;
        break;
      case 3:
        invaders[i].y--;
        break;
    }

    if (invaders[i].x >= MAX_WIDTH - 1 || invaders[i].x <= 0) {
      invaders[i].direction ^= 1;
    }

    if (invaders[i].y >= MAX_HEIGHT - 1) {
      invaders[i].direction = 3;
    }
  }
}

void drawInvaders() {
  for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
    if (invaders[i].x != -1 && invaders[i].y != -1) {
      printf("%c", ' ' + invaders[i].x);
    } else {
      printf(".");
    }
  }
  printf("\n");
}

int main() {
  initializeInvaders();
  moveInvaders();
  drawInvaders();

  return 0;
}