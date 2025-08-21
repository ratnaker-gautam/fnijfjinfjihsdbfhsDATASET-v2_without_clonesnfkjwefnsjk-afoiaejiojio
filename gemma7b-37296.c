//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: lively
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

#define BALL_SIZE 10

typedef struct Ball {
  int x;
  int y;
  int dx;
  int dy;
} Ball;

Ball ball;

void draw_ball() {
  printf("*\n");
  for (int y = ball.y - BALL_SIZE / 2; y <= ball.y + BALL_SIZE / 2; y++) {
    for (int x = ball.x - BALL_SIZE / 2; x <= ball.x + BALL_SIZE / 2; x++) {
      printf("o");
    }
    printf("\n");
  }
}

void move_ball() {
  ball.x += ball.dx;
  ball.y += ball.dy;

  if (ball.x >= WIDTH - 1) {
    ball.dx *= -1;
  } else if (ball.x <= 0) {
    ball.dx *= -1;
  }

  if (ball.y >= HEIGHT - 1) {
    ball.dy *= -1;
  } else if (ball.y <= 0) {
    ball.dy *= -1;
  }
}

void main() {
  ball.x = WIDTH / 2;
  ball.y = HEIGHT / 2;
  ball.dx = 1;
  ball.dy = 1;

  while (1) {
    move_ball();
    draw_ball();

    sleep(0.05);
  }
}