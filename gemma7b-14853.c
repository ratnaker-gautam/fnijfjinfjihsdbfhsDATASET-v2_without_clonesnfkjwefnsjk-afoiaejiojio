//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

#define NUM_INVADERS 10

typedef struct invader {
  int x, y;
  int dir;
} Invader;

Invader invaders[NUM_INVADERS];

void initialize_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    invaders[i].x = WIDTH / 2 - 10 + i * 20;
    invaders[i].y = HEIGHT - 1;
    invaders[i].dir = 1;
  }
}

void move_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    switch (invaders[i].dir) {
      case 1:
        invaders[i].x++;
        break;
      case -1:
        invaders[i].x--;
        break;
    }

    if (invaders[i].x >= WIDTH - 1) {
      invaders[i].dir = -1;
    } else if (invaders[i].x <= 0) {
      invaders[i].dir = 1;
    }
  }
}

void draw_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    printf(" ");
    for (int j = 0; j < invaders[i].x; j++) {
      printf("=");
    }
    printf("O");
    for (int j = invaders[i].x + 1; j < WIDTH; j++) {
      printf("=");
    }
    printf("\n");
  }
}

int main() {
  initialize_invaders();

  while (1) {
    move_invaders();
    draw_invaders();

    if (invaders[0].y <= 0) {
      printf("Game Over!");
      break;
    }

    sleep(0.1);
  }

  return 0;
}