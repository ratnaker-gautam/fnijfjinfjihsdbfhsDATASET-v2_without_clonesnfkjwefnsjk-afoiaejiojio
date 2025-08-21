//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Claude Shannon
#include <stdlib.h>
#include <stdio.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

typedef struct invader {
  int x;
  int y;
  int direction;
} invader;

invader invaders[5];

void draw_invaders() {
  for (int i = 0; i < 5; i++) {
    printf(" ");
    for (int j = 0; j < invaders[i].x; j++) {
      printf("=");
    }
    printf("O");
    for (int j = invaders[i].x + 1; j < SCREEN_WIDTH; j++) {
      printf("=");
    }
    printf("\n");
  }
}

void move_invaders() {
  for (int i = 0; i < 5; i++) {
    switch (invaders[i].direction) {
      case 0:
        invaders[i].x++;
        break;
      case 1:
        invaders[i].x--;
        break;
    }
  }
}

void update_invaders() {
  if (invaders[0].x >= SCREEN_WIDTH - 1) {
    invaders[0].direction = 1;
  }
  if (invaders[0].x <= 0) {
    invaders[0].direction = 0;
  }
}

int main() {
  for (int i = 0; i < 5; i++) {
    invaders[i].x = i;
    invaders[i].y = 0;
    invaders[i].direction = 0;
  }

  while (1) {
    draw_invaders();
    move_invaders();
    update_invaders();
  }

  return 0;
}