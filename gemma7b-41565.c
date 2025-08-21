//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 10

typedef struct invader {
  int x;
  int y;
  int direction;
} invader;

invader invaders[5];

void draw_invaders() {
  for (int i = 0; i < 5; i++) {
    switch (invaders[i].direction) {
      case 0:
        printf("|\t");
        break;
      case 1:
        printf("/\t");
        break;
      case 2:
        printf("\\\t");
        break;
      case 3:
        printf("|\t");
        break;
    }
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
      case 2:
        invaders[i].y++;
        break;
      case 3:
        invaders[i].y--;
        break;
    }

    if (invaders[i].x < LEFT_BOUND || invaders[i].x > RIGHT_BOUND) {
      invaders[i].direction *= -1;
    }

    if (invaders[i].y < 0) {
      invaders[i].direction = 2;
    }
  }
}

int main() {
  for (int i = 0; i < 5; i++) {
    invaders[i].x = i;
    invaders[i].y = 0;
    invaders[i].direction = 0;
  }

  int score = 0;

  while (!invaders[0].y) {
    draw_invaders();
    move_invaders();
    score++;
  }

  printf("Game Over! Your score is: %d", score);

  return 0;
}