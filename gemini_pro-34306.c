//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
  int x;
  int y;
  bool alive;
} Invader;

Invader invaders[50];

void init_invaders() {
  for (int i = 0; i < 50; i++) {
    invaders[i].x = rand() % WIDTH;
    invaders[i].y = rand() % HEIGHT;
    invaders[i].alive = true;
  }
}

void draw_invaders() {
  for (int i = 0; i < 50; i++) {
    if (invaders[i].alive) {
      printf("X");
    }
  }
}

void move_invaders() {
  for (int i = 0; i < 50; i++) {
    if (invaders[i].alive) {
      invaders[i].x += 1;
      if (invaders[i].x >= WIDTH) {
        invaders[i].x = 0;
      }
    }
  }
}

int main() {
  srand(time(NULL));

  init_invaders();

  while (true) {
    draw_invaders();
    move_invaders();
  }

  return 0;
}