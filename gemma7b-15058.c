//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 29

typedef struct invader {
  int x, y;
  char direction;
} invader_t;

invader_t invaders[5];

void draw_invaders() {
  for (int i = 0; i < 5; i++) {
    switch (invaders[i].direction) {
      case 'r':
        printf("R ");
        break;
      case 'l':
        printf("L ");
        break;
      case 'u':
        printf("U ");
        break;
      case 'd':
        printf("D ");
        break;
    }
  }
  printf("\n");
}

void move_invaders() {
  for (int i = 0; i < 5; i++) {
    switch (invaders[i].direction) {
      case 'r':
        invaders[i].x++;
        if (invaders[i].x > RIGHT_BOUND) invaders[i].direction = 'l';
        break;
      case 'l':
        invaders[i].x--;
        if (invaders[i].x < LEFT_BOUND) invaders[i].direction = 'r';
        break;
      case 'u':
        invaders[i].y--;
        break;
      case 'd':
        invaders[i].y++;
        break;
    }
  }
}

int main() {
  for (int i = 0; i < 5; i++) {
    invaders[i].x = i;
    invaders[i].y = 0;
  }

  while (1) {
    draw_invaders();
    move_invaders();
    sleep(1);
  }

  return 0;
}