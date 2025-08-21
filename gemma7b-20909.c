//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 10
#define BALL_SIZE 2

typedef struct Ball {
  int x, y;
  int dx, dy;
} Ball;

Ball ball;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == ball.x && y == ball.y) {
        printf("O ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void move_ball() {
  ball.x += ball.dx;
  ball.y += ball.dy;

  if (ball.x < 0 || ball.x >= MAP_SIZE) {
    ball.dx *= -1;
  }

  if (ball.y < 0 || ball.y >= MAP_SIZE) {
    ball.dy *= -1;
  }
}

int main() {
  ball.x = MAP_SIZE / 2;
  ball.y = MAP_SIZE / 2;
  ball.dx = 1;
  ball.dy = 1;

  draw_map();

  while (1) {
    move_ball();
    draw_map();

    if (ball.x == 0 || ball.x == MAP_SIZE - 1) {
      ball.dy *= -1;
    }

    if (ball.y == 0 || ball.y == MAP_SIZE - 1) {
      ball.dx *= -1;
    }

    sleep(1);
  }

  return 0;
}