//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
  int x;
  int y;
  int dx;
  int dy;
} Ball;

Ball ball;

void initialize_ball() {
  ball.x = GRID_SIZE / 2;
  ball.y = GRID_SIZE - 1;
  ball.dx = rand() % 2 - 1;
  ball.dy = -1;
}

void move_ball() {
  ball.x += ball.dx * 0.05;
  ball.y -= ball.dy * 0.05;
}

void draw_ball() {
  printf("O");
  printf(" ");
  for (int y = 0; y < ball.y; y++) {
    printf("=");
  }
  printf("\n");
}

void check_boundaries() {
  if (ball.x < 0) {
    ball.dx *= -1;
  }
  if (ball.x >= GRID_SIZE - BALL_SIZE) {
    ball.dx *= -1;
  }
  if (ball.y < 0) {
    ball.dy *= -1;
  }
}

int main() {
  initialize_ball();

  while (1) {
    move_ball();
    draw_ball();
    check_boundaries();

    if (ball.y >= GRID_SIZE - BALL_SIZE) {
      break;
    }
  }

  return 0;
}