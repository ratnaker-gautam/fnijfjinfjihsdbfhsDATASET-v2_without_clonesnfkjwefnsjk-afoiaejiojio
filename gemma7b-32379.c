//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 10

typedef struct invader {
  int x;
  int y;
  char direction;
} Invader;

Invader invaders[BOARD_SIZE];

void initialize_invaders() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    invaders[i].x = i;
    invaders[i].y = 0;
    invaders[i].direction = 'H';
  }
}

void move_invaders() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    switch (invaders[i].direction) {
      case 'H':
        invaders[i].x++;
        break;
      case 'V':
        invaders[i].y++;
        break;
      case 'L':
        invaders[i].x--;
        break;
      case 'U':
        invaders[i].y--;
        break;
    }

    if (invaders[i].x >= BOARD_SIZE - 1) {
      invaders[i].direction = 'V';
    } else if (invaders[i].x <= 0) {
      invaders[i].direction = 'L';
    }

    if (invaders[i].y >= BOARD_SIZE - 1) {
      invaders[i].direction = 'U';
    }
  }
}

void draw_board() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      for (int i = 0; i < BOARD_SIZE; i++) {
        if (invaders[i].x == x && invaders[i].y == y) {
          printf("X ");
        } else {
          printf("  ");
        }
      }

      printf("\n");
    }
  }
}

int main() {
  initialize_invaders();

  for (int i = 0; i < 10; i++) {
    move_invaders();
    draw_board();
  }

  return 0;
}