//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 20

typedef struct invader_s {
  int x;
  int y;
  int direction;
  int speed;
} invader_t;

invader_t invaders[50];

void initialize_invaders() {
  for (int i = 0; i < 50; i++) {
    invaders[i].x = -1;
    invaders[i].y = -1;
    invaders[i].direction = 0;
    invaders[i].speed = 1;
  }
}

void draw_invaders() {
  for (int i = 0; i < 50; i++) {
    if (invaders[i].x >= 0 && invaders[i].x < MAX_WIDTH && invaders[i].y >= 0 && invaders[i].y < MAX_HEIGHT) {
      printf("o");
    } else {
      printf(" ");
    }
  }
}

void move_invaders() {
  for (int i = 0; i < 50; i++) {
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

    if (invaders[i].x >= MAX_WIDTH - 1) {
      invaders[i].direction = 1;
    } else if (invaders[i].x <= 0) {
      invaders[i].direction = 0;
    }

    if (invaders[i].y >= MAX_HEIGHT - 1) {
      invaders[i].direction = 3;
    } else if (invaders[i].y <= 0) {
      invaders[i].direction = 2;
    }
  }
}

int main() {
  initialize_invaders();

  for (int i = 0; i < 100; i++) {
    draw_invaders();
    move_invaders();
    printf("\n");
  }

  return 0;
}