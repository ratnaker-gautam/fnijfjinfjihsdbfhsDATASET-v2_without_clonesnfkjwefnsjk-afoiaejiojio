//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

typedef struct invader {
  int x;
  int y;
  int direction;
} Invader;

Invader invaders[10];

void initializeInvaders() {
  for (int i = 0; i < 10; i++) {
    invaders[i].x = rand() % MAX_WIDTH;
    invaders[i].y = rand() % MAX_HEIGHT;
    invaders[i].direction = rand() % 2;
  }
}

void moveInvaders() {
  for (int i = 0; i < 10; i++) {
    switch (invaders[i].direction) {
      case 0:
        invaders[i].x++;
        break;
      case 1:
        invaders[i].x--;
        break;
    }

    if (invaders[i].x >= MAX_WIDTH || invaders[i].x <= 0) {
      invaders[i].direction *= -1;
    }

    invaders[i].y++;
  }
}

void drawInvaders() {
  for (int i = 0; i < 10; i++) {
    printf("X");
  }

  printf("\n");

  for (int i = 0; i < MAX_HEIGHT; i++) {
    for (int j = 0; j < MAX_WIDTH; j++) {
      for (int k = 0; k < 10; k++) {
        if (invaders[k].x == j && invaders[k].y == i) {
          printf("O");
        } else {
          printf(" ");
        }
      }
    }

    printf("\n");
  }
}

int main() {
  initializeInvaders();

  for (int i = 0; i < 10; i++) {
    moveInvaders();
    drawInvaders();
  }

  return 0;
}