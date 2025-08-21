//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Claude Shannon
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

typedef struct invader_s {
  int x;
  int y;
  int direction;
} invader_t;

invader_t invaders[MAX_WIDTH * MAX_HEIGHT];

void initialize_invaders() {
  for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
    invaders[i].x = -1;
    invaders[i].y = -1;
    invaders[i].direction = 0;
  }
}

void draw_invaders() {
  for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
    if (invaders[i].x >= 0 && invaders[i].x < MAX_WIDTH && invaders[i].y >= 0 && invaders[i].y < MAX_HEIGHT) {
      printf("%c", invaders[i].direction == 0 ? ' ' : '#');
    } else {
      printf(".");
    }
  }
  printf("\n");
}

void move_invaders() {
  time_t t = time(NULL);
  int dt = t % 50;

  for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
    if (invaders[i].x >= MAX_WIDTH - 1) {
      invaders[i].direction = 1;
    } else if (invaders[i].x <= 0) {
      invaders[i].direction = 0;
    }

    switch (invaders[i].direction) {
      case 0:
        invaders[i].x++;
        break;
      case 1:
        invaders[i].x--;
        break;
    }

    invaders[i].y++;
  }
}

int main() {
  initialize_invaders();

  for (int i = 0; i < 100; i++) {
    draw_invaders();
    move_invaders();
  }

  return 0;
}