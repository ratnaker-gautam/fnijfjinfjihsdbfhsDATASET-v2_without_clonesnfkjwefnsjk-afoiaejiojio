//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 5

#define NUM_INVADERS 10

typedef struct invader {
  int x, y;
  int direction;
} Invader;

Invader invaders[NUM_INVADERS];

void initialize_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    invaders[i].x = LEFT_BOUND + i;
    invaders[i].y = 0;
    invaders[i].direction = 1;
  }
}

void move_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    switch (invaders[i].direction) {
      case 1:
        invaders[i].x++;
        break;
      case -1:
        invaders[i].x--;
        break;
    }

    if (invaders[i].x >= RIGHT_BOUND || invaders[i].x <= LEFT_BOUND) {
      invaders[i].direction *= -1;
    }
  }
}

void draw_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    printf("%c ", invaders[i].x + 1, invaders[i].y + 1);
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