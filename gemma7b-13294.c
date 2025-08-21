//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 20

#define BALL_SIZE 5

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

Paddle player1;
Paddle player2;
Ball ball;

void initialize() {
  player1.x = WIDTH / 2 - PADDLE_WIDTH / 2;
  player1.y = HEIGHT - PADDLE_HEIGHT - 1;
  player1.dx = 0;
  player1.dy = -1;

  player2.x = WIDTH / 2 + PADDLE_WIDTH / 2;
  player2.y = 0;
  player2.dx = 0;
  player2.dy = 1;

  ball.x = WIDTH / 2;
  ball.y = HEIGHT / 2;
  ball.dx = 1;
  ball.dy = -1;
}

void move_paddle(Paddle *paddle) {
  if (paddle->y < 0) {
    paddle->y = 0;
  } else if (paddle->y > HEIGHT - PADDLE_HEIGHT) {
    paddle->y = HEIGHT - PADDLE_HEIGHT;
  }
  paddle->y += paddle->dy;
}

void move_ball(Ball *ball) {
  ball->x += ball->dx;
  ball->y += ball->dy;

  if (ball->x < 0) {
    ball->dx = -1;
  } else if (ball->x > WIDTH - BALL_SIZE) {
    ball->dx = 1;
  }

  if (ball->y < 0) {
    ball->dy = 1;
  } else if (ball->y > HEIGHT - BALL_SIZE) {
    ball->dy = -1;
  }
}

void collision(Paddle *paddle, Ball *ball) {
  if (ball->x + BALL_SIZE / 2 >= paddle->x && ball->x <= paddle->x + PADDLE_WIDTH && ball->y >= paddle->y && ball->y <= paddle->y + PADDLE_HEIGHT) {
    ball->dx *= -1;
  }
}

int main() {
  initialize();

  srand(time(NULL));

  while (1) {
    move_paddle(&player1);
    move_paddle(&player2);
    move_ball(&ball);
    collision(&player1, &ball);
    collision(&player2, &ball);

    printf("\033[2J");
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        if (x == ball.x && y == ball.y) {
          printf("O ");
        } else if (x == player1.x && y == player1.y) {
          printf("P ");
        } else if (x == player2.x && y == player2.y) {
          printf("p ");
        } else {
          printf(" ");
        }
      }
      printf("\n");
    }

    if (ball.x <= 0 || ball.x >= WIDTH - BALL_SIZE) {
      printf("Game Over!\n");
      break;
    }
  }

  return 0;
}