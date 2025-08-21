//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_SIZE 10
#define MAX_BALL_SIZE 5

typedef struct Paddle {
  int x;
  int y;
  int dx;
  int dy;
} Paddle;

typedef struct Ball {
  int x;
  int y;
  int dx;
  int dy;
} Ball;

Paddle p1;
Paddle p2;
Ball ball;

void initialize() {
  p1.x = 0;
  p1.y = MAX_PADDLE_SIZE - 1;
  p1.dx = 0;
  p1.dy = -1;

  p2.x = MAX_PADDLE_SIZE - 1;
  p2.y = 0;
  p2.dx = 0;
  p2.dy = 1;

  ball.x = MAX_BALL_SIZE / 2;
  ball.y = MAX_BALL_SIZE / 2;
  ball.dx = 1;
  ball.dy = 1;
}

void move_paddle(Paddle *paddle) {
  if (paddle->y > MAX_PADDLE_SIZE - 1) {
    paddle->y = MAX_PADDLE_SIZE - 1;
  } else if (paddle->y < 0) {
    paddle->y = 0;
  } else {
    paddle->y += paddle->dy;
  }
}

void move_ball(Ball *ball) {
  ball->x += ball->dx;
  ball->y += ball->dy;

  if (ball->x > p2.x) {
    ball->dx = -1;
  } else if (ball->x < p1.x) {
    ball->dx = 1;
  }

  if (ball->y > MAX_BALL_SIZE - 1) {
    ball->dy = -1;
  } else if (ball->y < 0) {
    ball->dy = 1;
  }
}

int main() {
  initialize();

  while (1) {
    move_paddle(&p1);
    move_paddle(&p2);
    move_ball(&ball);

    printf("P1: (%d, %d)\n", p1.x, p1.y);
    printf("P2: (%d, %d)\n", p2.x, p2.y);
    printf("Ball: (%d, %d)\n", ball.x, ball.y);

    if (ball.x == p2.x && ball.y == p2.y) {
      printf("Player 2 wins!\n");
      break;
    } else if (ball.x == p1.x && ball.y == p1.y) {
      printf("Player 1 wins!\n");
      break;
    }
  }

  return 0;
}