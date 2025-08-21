//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 10

#define BALL_SIZE 5

typedef struct Paddle {
  int x, y;
  char direction;
} Paddle;

typedef struct Ball {
  int x, y;
  char direction;
} Ball;

Paddle paddles[2];
Ball ball;

void initialize() {
  paddles[0].x = WIDTH / 2 - PADDLE_WIDTH / 2;
  paddles[0].y = HEIGHT - PADDLE_HEIGHT - 10;
  paddles[0].direction = 'r';

  paddles[1].x = WIDTH / 2 + PADDLE_WIDTH / 2;
  paddles[1].y = 10;
  paddles[1].direction = 'l';

  ball.x = WIDTH / 2;
  ball.y = HEIGHT / 2;
  ball.direction = 'u';
}

void move_paddles() {
  if (paddles[0].direction == 'r') {
    paddles[0].x++;
  } else if (paddles[0].direction == 'l') {
    paddles[0].x--;
  }

  if (paddles[1].direction == 'l') {
    paddles[1].x--;
  } else if (paddles[1].direction == 'r') {
    paddles[1].x++;
  }
}

void move_ball() {
  switch (ball.direction) {
    case 'u':
      ball.y--;
      break;
    case 'd':
      ball.y++;
      break;
    case 'r':
      ball.x++;
      break;
    case 'l':
      ball.x--;
      break;
  }
}

void check_boundaries() {
  if (ball.x < 0) {
    ball.direction = 'r';
  } else if (ball.x >= WIDTH) {
    ball.direction = 'l';
  }

  if (ball.y < 0) {
    ball.direction = 'u';
  } else if (ball.y >= HEIGHT) {
    ball.direction = 'd';
  }
}

void draw() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == ball.x && y == ball.y) {
        printf("o ");
      } else if (x == paddles[0].x && y == paddles[0].y) {
        printf("P ");
      } else if (x == paddles[1].x && y == paddles[1].y) {
        printf("P ");
      } else {
        printf(" ");
      }
    }

    printf("\n");
  }
}

int main() {
  initialize();

  while (1) {
    move_paddles();
    move_ball();
    check_boundaries();
    draw();

    if (ball.y == paddles[0].y) {
      ball.direction = 'u';
    } else if (ball.y == paddles[1].y) {
      ball.direction = 'd';
    }

    sleep(0.05);
  }

  return 0;
}