//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 80

#define NUM_INVADERS 5

typedef struct invader {
  int x, y;
  char direction;
} invader;

invader invaders[NUM_INVADERS];

void initialize_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    invaders[i].x = LEFT_BOUND + i;
    invaders[i].y = 0;
    invaders[i].direction = 'R';
  }
}

void move_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    switch (invaders[i].direction) {
      case 'R':
        invaders[i].x++;
        break;
      case 'L':
        invaders[i].x--;
        break;
      case 'U':
        invaders[i].y--;
        break;
      case 'D':
        invaders[i].y++;
        break;
    }

    if (invaders[i].x > RIGHT_BOUND) {
      invaders[i].direction = 'L';
    } else if (invaders[i].x < LEFT_BOUND) {
      invaders[i].direction = 'R';
    }
  }
}

void draw_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    printf(" ");
    for (int j = 0; j < invaders[i].x; j++) {
      printf("_");
    }
    printf("O ");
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