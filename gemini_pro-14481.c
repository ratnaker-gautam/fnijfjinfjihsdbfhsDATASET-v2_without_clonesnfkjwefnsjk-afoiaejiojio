//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 24

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 2

#define BALL_RADIUS 1

typedef struct {
  double x, y;
} Vector;

typedef struct {
  Vector pos;
  Vector vel;
  double radius;
} Ball;

typedef struct {
  Vector pos;
  double width, height;
} Paddle;

Ball ball;
Paddle paddle;

void init_game() {
  ball.pos = (Vector){WIDTH / 2, HEIGHT / 2};
  ball.vel = (Vector){1, 1};
  ball.radius = BALL_RADIUS;

  paddle.pos = (Vector){WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - PADDLE_HEIGHT};
  paddle.width = PADDLE_WIDTH;
  paddle.height = PADDLE_HEIGHT;
}

void update_game() {
  // Update ball position
  ball.pos.x += ball.vel.x;
  ball.pos.y += ball.vel.y;

  // Check for collisions with walls
  if (ball.pos.x < 0 || ball.pos.x > WIDTH) {
    ball.vel.x = -ball.vel.x;
  }
  if (ball.pos.y < 0) {
    ball.vel.y = -ball.vel.y;
  }
  if (ball.pos.y > HEIGHT) {
    init_game();
  }

  // Check for collisions with paddle
  if (ball.pos.y + ball.radius > paddle.pos.y &&
      ball.pos.y - ball.radius < paddle.pos.y + paddle.height &&
      ball.pos.x + ball.radius > paddle.pos.x &&
      ball.pos.x - ball.radius < paddle.pos.x + paddle.width) {
    ball.vel.y = -ball.vel.y;
  }
}

void draw_game() {
  // Clear the screen
  printf("\033[2J");

  // Draw the walls
  for (int i = 0; i < WIDTH; i++) {
    printf("-");
  }
  printf("\n");
  for (int i = 1; i < HEIGHT - 1; i++) {
    printf("|");
    for (int j = 1; j < WIDTH - 1; j++) {
      printf(" ");
    }
    printf("|\n");
  }
  for (int i = 0; i < WIDTH; i++) {
    printf("-");
  }
  printf("\n");

  // Draw the paddle
  for (int i = 0; i < paddle.width; i++) {
    printf("=");
  }
  printf("\n");

  // Draw the ball
  printf("o");
}

int main() {
  init_game();

  while (1) {
    update_game();
    draw_game();
  }

  return 0;
}