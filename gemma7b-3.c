//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 10

#define BALL_SIZE 5

typedef struct Ball {
  int x, y;
  int dx, dy;
} Ball;

typedef struct Paddle {
  int x, y;
  int dx, dy;
} Paddle;

Ball ball;
Paddle paddle1, paddle2;

void initialize() {
  ball.x = WIDTH / 2;
  ball.y = HEIGHT / 2;
  ball.dx = 1;
  ball.dy = -1;

  paddle1.x = 0;
  paddle1.y = HEIGHT - PADDLE_HEIGHT - 1;
  paddle1.dx = 0;
  paddle1.dy = -1;

  paddle2.x = WIDTH - PADDLE_WIDTH - 1;
  paddle2.y = 0;
  paddle2.dx = 0;
  paddle2.dy = 1;
}

void move_ball() {
  ball.x += ball.dx * 0.05;
  ball.y += ball.dy * 0.05;

  if (ball.x + ball.dx * 0.05 > WIDTH - BALL_SIZE || ball.x + ball.dx * 0.05 < 0) {
    ball.dx *= -1;
  }

  if (ball.y + ball.dy * 0.05 > HEIGHT - BALL_SIZE || ball.y + ball.dy * 0.05 < 0) {
    ball.dy *= -1;
  }
}

void move_paddles() {
  if (ball.x < paddle1.x) {
    paddle1.dx = -1;
  } else if (ball.x > paddle1.x) {
    paddle1.dx = 1;
  } else {
    paddle1.dx = 0;
  }

  if (ball.y < paddle2.y) {
    paddle2.dy = -1;
  } else if (ball.y > paddle2.y) {
    paddle2.dy = 1;
  } else {
    paddle2.dy = 0;
  }
}

void draw() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == ball.x && y == ball.y) {
        printf("o");
      } else if (x == paddle1.x && y == paddle1.y) {
        printf("P");
      } else if (x == paddle2.x && y == paddle2.y) {
        printf("p");
      } else {
        printf(".");
      }
    }

    printf("\n");
  }
}

int main() {
  initialize();

  while (1) {
    move_ball();
    move_paddles();
    draw();

    if (ball.x >= WIDTH - BALL_SIZE || ball.x <= 0) {
      printf("Game Over!\n");
      break;
    }
  }

  return 0;
}