//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

#define invader_WIDTH 5
#define invader_HEIGHT 3

typedef struct invader {
  int x;
  int y;
  int direction;
  int speed;
} invader;

invader invaders[MAX_WIDTH * MAX_HEIGHT];

void initialize_invaders() {
  for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
    invaders[i].x = -1;
    invaders[i].y = -1;
    invaders[i].direction = 0;
    invaders[i].speed = 1;
  }
}

void move_invaders() {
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

    if (invaders[i].x >= MAX_WIDTH - invader_WIDTH || invaders[i].x <= 0) {
      invaders[i].direction ^= 1;
    }

    if (invaders[i].y >= MAX_HEIGHT - invader_HEIGHT) {
      invaders[i].direction = 3;
    }
  }
}

void draw_invaders() {
  for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
    if (invaders[i].x != -1 && invaders[i].y != -1) {
      printf("%c ", invaders[i].x * invader_WIDTH + 1, invaders[i].y * invader_HEIGHT + 1);
    } else {
      printf(" ");
    }
  }
  printf("\n");
}

int main() {
  initialize_invaders();

  for (int i = 0; i < 10; i++) {
    move_invaders();
    draw_invaders();
  }

  return 0;
}