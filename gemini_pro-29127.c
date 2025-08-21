//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 5
#define BALL_SPEED 5

typedef struct {
  int x, y;
} Vector;

typedef struct {
  Vector position;
  Vector velocity;
} Ball;

typedef struct {
  Vector position;
  int score;
} Paddle;

void init_ball(Ball *ball) {
  ball->position.x = WIDTH / 2;
  ball->position.y = HEIGHT / 2;
  ball->velocity.x = BALL_SPEED;
  ball->velocity.y = BALL_SPEED;
}

void init_paddle(Paddle *paddle) {
  paddle->position.x = 0;
  paddle->position.y = HEIGHT / 2;
  paddle->score = 0;
}

void move_paddle(Paddle *paddle, int direction) {
  paddle->position.y += direction * BALL_SPEED;
  if (paddle->position.y < 0) {
    paddle->position.y = 0;
  } else if (paddle->position.y > HEIGHT - PADDLE_WIDTH) {
    paddle->position.y = HEIGHT - PADDLE_WIDTH;
  }
}

void move_ball(Ball *ball, Paddle *paddle) {
  ball->position.x += ball->velocity.x;
  ball->position.y += ball->velocity.y;

  if (ball->position.x < 0) {
    paddle->score++;
    init_ball(ball);
  } else if (ball->position.x > WIDTH) {
    paddle->score++;
    init_ball(ball);
  }

  if (ball->position.y < 0 || ball->position.y > HEIGHT) {
    ball->velocity.y = -ball->velocity.y;
  }

  if (ball->position.x == paddle->position.x + PADDLE_WIDTH &&
      ball->position.y >= paddle->position.y &&
      ball->position.y <= paddle->position.y + PADDLE_WIDTH) {
    ball->velocity.x = -ball->velocity.x;
  }
}

void draw_screen(Ball *ball, Paddle *paddle) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (ball->position.x == j && ball->position.y == i) {
        printf("o");
      } else if (paddle->position.x == j && i >= paddle->position.y && i < paddle->position.y + PADDLE_WIDTH) {
        printf("|");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  Ball ball;
  Paddle paddle;

  init_ball(&ball);
  init_paddle(&paddle);

  srand(time(NULL));

  while (paddle.score < 10) {
    int direction = rand() % 3 - 1;
    move_paddle(&paddle, direction);
    move_ball(&ball, &paddle);
    draw_screen(&ball, &paddle);
  }

  return 0;
}