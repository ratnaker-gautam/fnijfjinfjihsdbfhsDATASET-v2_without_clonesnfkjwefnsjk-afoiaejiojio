//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 600
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100
#define BALL_RADIUS 10

typedef struct {
  int x, y;
} Point;

typedef struct {
  Point pos;
  Point vel;
} Ball;

typedef struct {
  Point pos;
} Paddle;

typedef struct {
  Ball ball;
  Paddle paddle;
  bool bricks[WIDTH / 10][HEIGHT / 10];
} Game;

Game game;

void init_game() {
  game.ball.pos.x = WIDTH / 2;
  game.ball.pos.y = HEIGHT / 2;
  game.ball.vel.x = 1;
  game.ball.vel.y = 1;

  game.paddle.pos.x = WIDTH - PADDLE_WIDTH;
  game.paddle.pos.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

  for (int i = 0; i < WIDTH / 10; i++) {
    for (int j = 0; j < HEIGHT / 10; j++) {
      game.bricks[i][j] = true;
    }
  }
}

void update_game() {
  // Update ball position
  game.ball.pos.x += game.ball.vel.x;
  game.ball.pos.y += game.ball.vel.y;

  // Check for collision with walls
  if (game.ball.pos.x < 0) {
    game.ball.vel.x = -game.ball.vel.x;
  } else if (game.ball.pos.x > WIDTH) {
    game.ball.vel.x = -game.ball.vel.x;
  }
  if (game.ball.pos.y < 0) {
    game.ball.vel.y = -game.ball.vel.y;
  } else if (game.ball.pos.y > HEIGHT) {
    game.ball.vel.y = -game.ball.vel.y;
  }

  // Check for collision with paddle
  if (game.ball.pos.x + BALL_RADIUS >= game.paddle.pos.x &&
      game.ball.pos.x - BALL_RADIUS <= game.paddle.pos.x + PADDLE_WIDTH &&
      game.ball.pos.y + BALL_RADIUS >= game.paddle.pos.y &&
      game.ball.pos.y - BALL_RADIUS <= game.paddle.pos.y + PADDLE_HEIGHT) {
    game.ball.vel.y = -game.ball.vel.y;
  }

  // Check for collision with bricks
  for (int i = 0; i < WIDTH / 10; i++) {
    for (int j = 0; j < HEIGHT / 10; j++) {
      if (game.bricks[i][j]) {
        if (game.ball.pos.x + BALL_RADIUS >= i * 10 &&
            game.ball.pos.x - BALL_RADIUS <= (i + 1) * 10 &&
            game.ball.pos.y + BALL_RADIUS >= j * 10 &&
            game.ball.pos.y - BALL_RADIUS <= (j + 1) * 10) {
          game.bricks[i][j] = false;
          game.ball.vel.y = -game.ball.vel.y;
        }
      }
    }
  }
}

void draw_game() {
  // Clear the screen
  system("clear");

  // Draw the ball
  for (int i = 0; i < BALL_RADIUS; i++) {
    for (int j = 0; j < BALL_RADIUS; j++) {
      if (i * i + j * j <= BALL_RADIUS * BALL_RADIUS) {
        printf("O");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }

  // Draw the paddle
  for (int i = 0; i < PADDLE_HEIGHT; i++) {
    for (int j = 0; j < PADDLE_WIDTH; j++) {
      printf("|");
    }
    printf("\n");
  }

  // Draw the bricks
  for (int i = 0; i < WIDTH / 10; i++) {
    for (int j = 0; j < HEIGHT / 10; j++) {
      if (game.bricks[i][j]) {
        printf("[]");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }
}

int main() {
  init_game();

  while (true) {
    update_game();
    draw_game();
  }

  return 0;
}