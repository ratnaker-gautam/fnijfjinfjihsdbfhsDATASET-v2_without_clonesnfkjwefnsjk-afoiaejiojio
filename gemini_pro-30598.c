//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 4
#define PADDLE_HEIGHT 5
#define BALL_SIZE 2

typedef struct {
  int x;
  int y;
  int dx;
  int dy;
} Ball;

typedef struct {
  int x;
  int y;
} Paddle;

void draw_border() {
  for (int i = 0; i < WIDTH; i++) {
    printf("#");
  }
  printf("\n");
}

void draw_paddle(Paddle paddle) {
  for (int i = 0; i < PADDLE_HEIGHT; i++) {
    printf("||");
  }
  printf("\n");
}

void draw_ball(Ball ball) {
  printf("O");
}

void move_ball(Ball *ball) {
  ball->x += ball->dx;
  ball->y += ball->dy;
}

void check_collision(Ball *ball, Paddle *paddle) {
  if (ball->x <= paddle->x + PADDLE_WIDTH && ball->y >= paddle->y && ball->y <= paddle->y + PADDLE_HEIGHT) {
    ball->dx = -ball->dx;
  }
  if (ball->x <= 0 || ball->x >= WIDTH) {
    ball->dx = -ball->dx;
  }
  if (ball->y <= 0 || ball->y >= HEIGHT) {
    ball->dy = -ball->dy;
  }
}

void move_paddle(Paddle *paddle, char key) {
  if (key == 'w' || key == 'W') {
    paddle->y--;
  }
  if (key == 's' || key == 'S') {
    paddle->y++;
  }
  if (paddle->y < 0) {
    paddle->y = 0;
  }
  if (paddle->y > HEIGHT - PADDLE_HEIGHT) {
    paddle->y = HEIGHT - PADDLE_HEIGHT;
  }
}

int main() {
  srand(time(NULL));

  Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};
  Paddle paddle = {0, HEIGHT / 2};
  Paddle ai_paddle = {WIDTH - PADDLE_WIDTH, HEIGHT / 2};

  while (1) {
    draw_border();
    draw_paddle(paddle);
    draw_paddle(ai_paddle);
    draw_ball(ball);

    char key = getchar();
    move_paddle(&paddle, key);

    move_ball(&ball);
    check_collision(&ball, &paddle);
    check_collision(&ball, &ai_paddle);

    // AI opponent
    if (ball.x > ai_paddle.x) {
      move_paddle(&ai_paddle, 's');
    } else if (ball.x < ai_paddle.x) {
      move_paddle(&ai_paddle, 'w');
    }
  }

  return 0;
}