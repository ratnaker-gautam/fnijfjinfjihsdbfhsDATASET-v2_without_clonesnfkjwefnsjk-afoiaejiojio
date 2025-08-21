//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 50
#define MAP_HEIGHT 20

#define NUM_INVADERS 10

typedef struct invader {
  int x;
  int y;
  int direction;
} invader;

invader invaders[NUM_INVADERS];

void initialize_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    invaders[i].x = 0;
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
      case 2:
        invaders[i].x--;
        break;
      case 3:
        invaders[i].y++;
        break;
      case 4:
        invaders[i].y--;
        break;
    }

    if (invaders[i].x >= MAP_WIDTH - 1) {
      invaders[i].direction = 2;
    } else if (invaders[i].x <= 0) {
      invaders[i].direction = 1;
    }

    if (invaders[i].y >= MAP_HEIGHT - 1) {
      invaders[i].direction = 4;
    } else if (invaders[i].y <= 0) {
      invaders[i].direction = 3;
    }
  }
}

void draw_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i].x == x && invaders[i].y == y) {
          printf("I");
        } else {
          printf(".");
        }
      }

      printf("\n");
    }
  }
}

int main() {
  initialize_invaders();

  while (1) {
    move_invaders();
    draw_map();

    if (invaders[0].y >= MAP_HEIGHT - 1) {
      printf("Game Over!");
      break;
    }

    sleep(1);
  }

  return 0;
}