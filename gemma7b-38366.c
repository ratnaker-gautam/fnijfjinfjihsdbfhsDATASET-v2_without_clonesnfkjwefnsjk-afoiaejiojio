//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_SIZE 10
#define BALL_SIZE 5

struct Paddle {
  int x;
  int y;
  int dx;
  int dy;
};

struct Ball {
  int x;
  int y;
  int dx;
  int dy;
};

void initialize(struct Paddle *paddle, struct Ball *ball)
{
  paddle->x = WIDTH / 2 - PADDLE_SIZE / 2;
  paddle->y = HEIGHT - PADDLE_SIZE - 1;
  paddle->dx = 0;
  paddle->dy = -1;

  ball->x = WIDTH / 2;
  ball->y = HEIGHT / 2 - BALL_SIZE / 2;
  ball->dx = rand() % 2 ? 1 : -1;
  ball->dy = -1;
}

void move_paddle(struct Paddle *paddle)
{
  if (paddle->y < 0)
    paddle->dy = 1;
  else if (paddle->y >= HEIGHT - PADDLE_SIZE)
    paddle->dy = -1;
  paddle->y += paddle->dy;
}

void move_ball(struct Ball *ball)
{
  ball->x += ball->dx;
  ball->y += ball->dy;

  if (ball->x < 0)
    ball->dx = 1;
  else if (ball->x >= WIDTH)
    ball->dx = -1;

  if (ball->y < 0)
    ball->dy = 1;
  else if (ball->y >= HEIGHT)
    ball->dy = -1;
}

void game_loop(struct Paddle *paddle, struct Ball *ball)
{
  move_paddle(paddle);
  move_ball(ball);

  if (ball->x == paddle->x && ball->y == paddle->y)
  {
    ball->dx *= -1;
    ball->dy *= -1;
  }
}

int main()
{
  struct Paddle paddle;
  struct Ball ball;

  initialize(&paddle, &ball);

  while (1)
  {
    game_loop(&paddle, &ball);

    system("clear");
    printf("Press any key to continue...");
    getchar();
  }

  return 0;
}