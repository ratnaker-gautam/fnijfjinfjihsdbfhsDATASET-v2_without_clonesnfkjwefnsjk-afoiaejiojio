//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PILES 5
#define MAX_BALLS 10

typedef struct Ball {
  int x, y, dx, dy;
} Ball;

Ball balls[MAX_BALLS];

void initialize_balls() {
  for (int i = 0; i < MAX_BALLS; i++) {
    balls[i].x = rand() % MAX_PILES;
    balls[i].y = rand() % MAX_PILES;
    balls[i].dx = rand() % 2 - 1;
    balls[i].dy = rand() % 2 - 1;
  }
}

void move_balls() {
  for (int i = 0; i < MAX_BALLS; i++) {
    balls[i].x += balls[i].dx;
    balls[i].y += balls[i].dy;

    if (balls[i].x >= MAX_PILES || balls[i].x < 0) {
      balls[i].dx *= -1;
    }

    if (balls[i].y >= MAX_PILES || balls[i].y < 0) {
      balls[i].dy *= -1;
    }
  }
}

int main() {
  initialize_balls();

  while (1) {
    move_balls();

    for (int i = 0; i < MAX_BALLS; i++) {
      printf("Ball %d: (%d, %d)\n", i + 1, balls[i].x, balls[i].y);
    }

    sleep(1);
  }

  return 0;
}