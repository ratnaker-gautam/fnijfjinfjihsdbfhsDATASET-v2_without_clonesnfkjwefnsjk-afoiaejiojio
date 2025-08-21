//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50

#define UP_BOUND 0
#define DOWN_BOUND 20

typedef struct invader {
  int x;
  int y;
  char direction;
} invader;

invader invaders[5];

void initialize_invasors() {
  for (int i = 0; i < 5; i++) {
    invaders[i].x = LEFT_BOUND + i;
    invaders[i].y = DOWN_BOUND;
    invaders[i].direction = 'R';
  }
}

void move_invasors() {
  for (int i = 0; i < 5; i++) {
    switch (invaders[i].direction) {
      case 'R':
        invaders[i].x++;
        if (invaders[i].x >= RIGHT_BOUND) {
          invaders[i].direction = 'D';
        }
        break;
      case 'D':
        invaders[i].y--;
        if (invaders[i].y <= UP_BOUND) {
          invaders[i].direction = 'L';
        }
        break;
      case 'L':
        invaders[i].x--;
        if (invaders[i].x <= LEFT_BOUND) {
          invaders[i].direction = 'U';
        }
        break;
      case 'U':
        invaders[i].y++;
        if (invaders[i].y >= DOWN_BOUND) {
          invaders[i].direction = 'R';
        }
        break;
    }
  }
}

void draw_invasors() {
  for (int i = 0; i < 5; i++) {
    printf("(");
    printf("%d, %d)", invaders[i].x, invaders[i].y);
    printf(") ");
  }
  printf("\n");
}

int main() {
  initialize_invasors();

  for (int i = 0; i < 10; i++) {
    move_invasors();
    draw_invasors();
  }

  return 0;
}