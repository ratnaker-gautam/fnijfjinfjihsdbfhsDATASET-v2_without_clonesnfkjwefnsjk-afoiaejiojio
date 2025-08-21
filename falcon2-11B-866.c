//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define SPEED 5
#define PADDLE_SIZE 30
#define PADDLE_OFFSET 10
#define SCORE_WIDTH 100
#define SCORE_HEIGHT 20
#define SCORE_FONT 1
#define SCORE_COLOR 0xFF0000
#define BALL_SIZE 15
#define BALL_COLOR 0xFFFF00
#define BACKGROUND_COLOR 0xC0C0C0

typedef struct {
  int x;
  int y;
  int dx;
  int dy;
} Ball;

typedef struct {
  int x;
  int y;
  int width;
  int height;
} Paddle;

Ball ball;
Paddle paddle;
Paddle paddle2;

void drawPaddle(Paddle paddle) {
  int color = 0xFF0000;
  int x = paddle.x;
  int y = paddle.y;
  int width = paddle.width;
  int height = paddle.height;
  int paddle_x = x + paddle.width / 2;
  int paddle_y = y + paddle.height / 2;

  if (paddle_x <= 0 || paddle_x + width >= WIDTH) {
    color = 0xFF0000;
  }
  if (paddle_y <= 0 || paddle_y + height >= HEIGHT) {
    color = 0xFF0000;
  }

  printf("Paddle x: %d y: %d width: %d height: %d\n", paddle_x, paddle_y, width, height);

  if (color == 0xFF0000) {
    printf("Paddle x: %d y: %d width: %d height: %d\n", paddle_x, paddle_y, width, height);
    printf("Paddle x: %d y: %d width: %d height: %d\n", paddle_x - paddle.width / 2, paddle_y, width, height);
    printf("Paddle x: %d y: %d width: %d height: %d\n", paddle_x + paddle.width / 2, paddle_y, width, height);
    printf("Paddle x: %d y: %d width: %d height: %d\n", paddle_x, paddle_y - paddle.height / 2, width, height);
    printf("Paddle x: %d y: %d width: %d height: %d\n", paddle_x, paddle_y + paddle.height / 2, width, height);
  }
}

void drawScore(int score1, int score2) {
  int score_color = SCORE_COLOR;
  int score_width = SCORE_WIDTH;
  int score_height = SCORE_HEIGHT;
  int score_font = SCORE_FONT;
  int x = WIDTH - score_width / 2;
  int y = HEIGHT - score_height;

  printf("Drawing Score %d %d\n", score1, score2);
  printf("Drawing Score %d %d\n", score1, score2);
  printf("Drawing Score %d %d\n", score1, score2);
  printf("Drawing Score %d %d\n", score1, score2);
  printf("Drawing Score %d %d\n", score1, score2);
  printf("Drawing Score %d %d\n", score1, score2);
}

int main(void) {
  srand(time(NULL));

  ball.x = WIDTH / 2 - BALL_SIZE / 2;
  ball.y = HEIGHT / 2 - BALL_SIZE / 2;
  ball.dx = SPEED;
  ball.dy = -SPEED;

  paddle.x = WIDTH / 2 - PADDLE_SIZE / 2;
  paddle.y = HEIGHT - PADDLE_SIZE - PADDLE_OFFSET;
  paddle.width = PADDLE_SIZE;
  paddle.height = PADDLE_SIZE;

  paddle2.x = WIDTH / 2 + PADDLE_SIZE / 2;
  paddle2.y = HEIGHT - PADDLE_SIZE - PADDLE_OFFSET;
  paddle2.width = PADDLE_SIZE;
  paddle2.height = PADDLE_SIZE;

  while (1) {
    drawPaddle(paddle);
    drawPaddle(paddle2);
    drawScore(0, 0);

    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x < 0 || ball.x > WIDTH - BALL_SIZE || ball.y < 0 || ball.y > HEIGHT - BALL_SIZE) {
      ball.dx *= -1;
      ball.dy *= -1;
    }

    if (ball.x >= paddle.x && ball.x <= paddle.x + paddle.width && ball.y >= paddle.y && ball.y <= paddle.y + paddle.height) {
      ball.dx *= -1;
    }

    if (ball.x >= paddle2.x && ball.x <= paddle2.x + paddle2.width && ball.y >= paddle2.y && ball.y <= paddle2.y + paddle2.height) {
      ball.dx *= -1;
    }

    if (ball.y < BALL_SIZE && ball.dy > 0) {
      ball.dy *= -1;
    }

    if (ball.y > HEIGHT - BALL_SIZE && ball.dy < 0) {
      ball.dy *= -1;
    }

    if (ball.dx > 0) {
      drawScore(ball.x, paddle.x);
    }
    if (ball.dx < 0) {
      drawScore(paddle.x, ball.x);
    }

    if (ball.dy > 0) {
      drawScore(ball.y, paddle2.y);
    }
    if (ball.dy < 0) {
      drawScore(paddle2.y, ball.y);
    }

    if (ball.y < BALL_SIZE) {
      drawScore(paddle2.y, ball.y);
    }
    if (ball.y > HEIGHT - BALL_SIZE) {
      drawScore(paddle.y, ball.y);
    }

    if (ball.y <= 0 && ball.dx > 0) {
      drawScore(paddle.y, ball.y);
    }
    if (ball.y >= HEIGHT - BALL_SIZE && ball.dx < 0) {
      drawScore(paddle2.y, ball.y);
    }

    printf("x: %d y: %d dx: %d dy: %d\n", ball.x, ball.y, ball.dx, ball.dy);
    printf("x: %d y: %d dx: %d dy: %d\n", paddle.x, paddle.y, paddle.width, paddle.height);
    printf("x: %d y: %d dx: %d dy: %d\n", paddle2.x, paddle2.y, paddle2.width, paddle2.height);

    sleep(1);
  }
}