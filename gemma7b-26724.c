//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

#define BLOCK_SIZE 20

typedef struct Block {
  int x;
  int y;
  int state;
} Block;

Block blocks[WIDTH * HEIGHT];

void init_blocks() {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    blocks[i].x = i % WIDTH;
    blocks[i].y = i / WIDTH;
    blocks[i].state = 0;
  }
}

void draw_blocks() {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    if (blocks[i].state == 1) {
      printf("X ");
    } else {
      printf(". ");
    }
  }
  printf("\n");
}

void move_block(int dx, int dy) {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    if (blocks[i].state == 1) {
      blocks[i].x += dx;
      blocks[i].y += dy;
    }
  }
}

int main() {
  init_blocks();
  draw_blocks();

  move_block(1, 0);
  draw_blocks();

  move_block(-1, 0);
  draw_blocks();

  return 0;
}