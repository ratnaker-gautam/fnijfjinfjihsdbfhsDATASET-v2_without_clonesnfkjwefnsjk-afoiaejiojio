//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

typedef struct invader_s {
  int x, y, dx, dy;
} invader_t;

invader_t invaders[WIDTH * HEIGHT];

void initialize_invasions() {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    invaders[i].x = -1;
    invaders[i].y = -1;
    invaders[i].dx = 0;
    invaders[i].dy = 0;
  }
}

void draw_invasions() {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    if (invaders[i].x != -1 && invaders[i].y != -1) {
      printf("%c", 219);
    } else {
      printf(" ");
    }
  }
  printf("\n");
}

void move_invasions() {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    invaders[i].x += invaders[i].dx;
    invaders[i].y += invaders[i].dy;

    if (invaders[i].x >= WIDTH - 1) {
      invaders[i].dx = -1;
    } else if (invaders[i].x <= 0) {
      invaders[i].dx = 1;
    }

    if (invaders[i].y >= HEIGHT - 1) {
      invaders[i].dy = -1;
    } else if (invaders[i].y <= 0) {
      invaders[i].dy = 1;
    }
  }
}

int main() {
  initialize_invasions();

  while (1) {
    draw_invasions();
    move_invasions();
    sleep(1);
  }

  return 0;
}