//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

typedef struct invader {
  int x;
  int y;
  int direction;
} invader;

invader invaders[HEIGHT][WIDTH];

void initializeInvaders() {
  for (int h = 0; h < HEIGHT; h++) {
    for (int w = 0; w < WIDTH; w++) {
      invaders[h][w].x = w;
      invaders[h][w].y = h;
      invaders[h][w].direction = 1;
    }
  }
}

void moveInvaders() {
  for (int h = 0; h < HEIGHT; h++) {
    for (int w = 0; w < WIDTH; w++) {
      switch (invaders[h][w].direction) {
        case 1:
          invaders[h][w].x++;
          break;
        case 2:
          invaders[h][w].x--;
          break;
        case 3:
          invaders[h][w].y++;
          break;
        case 4:
          invaders[h][w].y--;
          break;
      }
    }
  }
}

void drawInvaders() {
  for (int h = 0; h < HEIGHT; h++) {
    for (int w = 0; w < WIDTH; w++) {
      if (invaders[h][w].x >= WIDTH - 1 || invaders[h][w].x <= 0) {
        invaders[h][w].direction *= -1;
      }
      if (invaders[h][w].y >= HEIGHT - 1) {
        printf("Game Over!\n");
        exit(0);
      }
      printf("%c ", invaders[h][w].x + 1);
    }
    printf("\n");
  }
}

int main() {
  initializeInvaders();
  moveInvaders();
  drawInvaders();

  return 0;
}