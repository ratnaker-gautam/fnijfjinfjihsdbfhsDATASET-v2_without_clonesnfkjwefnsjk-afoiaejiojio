//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const int PADDLE_WIDTH = 10;
const int PADDLE_HEIGHT = 100;
const int BALL_RADIUS = 5;
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

typedef struct {
  int x, y;
} Point;

typedef struct {
  Point position;
  int velocity_x, velocity_y;
  int radius;
} Ball;

typedef struct {
  int x, y;
} Paddle;

Ball ball;
Paddle paddle_left, paddle_right;
int score_left, score_right;

void draw_paddle(Paddle paddle) {
  int paddle_width = PADDLE_WIDTH;
  int paddle_height = PADDLE_HEIGHT;
  int x = paddle.x * paddle_width;
  int y = paddle.y * paddle_height;
  int width = paddle_width / 2;
  int height = paddle_height / 2;

  printf("X: %d, Y: %d\n", x, y);
  printf("Width: %d, Height: %d\n", width, height);
}

void draw_ball(Ball ball) {
  int ball_radius = BALL_RADIUS;
  int x = ball.position.x * 2;
  int y = ball.position.y * 2;

  printf("X: %d, Y: %d\n", x, y);
  printf("Radius: %d\n", ball_radius);
}

void draw_score(int score_left, int score_right) {
  printf("Score Left: %d, Score Right: %d\n", score_left, score_right);
}

void update_ball(Ball ball) {
  int ball_radius = BALL_RADIUS;
  int x = ball.position.x * 2;
  int y = ball.position.y * 2;

  ball.velocity_x += (rand() % 2) - 1;
  ball.velocity_y += (rand() % 2) - 1;

  ball.position.x += ball.velocity_x;
  ball.position.y += ball.velocity_y;

  if (ball.position.x - ball_radius < 0) {
    ball.velocity_x = -ball.velocity_x;
    ball.position.x = ball_radius;
  } else if (ball.position.x + ball_radius > WINDOW_WIDTH) {
    ball.velocity_x = -ball.velocity_x;
    ball.position.x = WINDOW_WIDTH - ball_radius;
  }

  if (ball.position.y - ball_radius < 0) {
    ball.velocity_y = -ball.velocity_y;
    ball.position.y = ball_radius;
  } else if (ball.position.y + ball_radius > WINDOW_HEIGHT) {
    ball.velocity_y = -ball.velocity_y;
    ball.position.y = WINDOW_HEIGHT - ball_radius;
  }
}

int main() {
  srand(time(NULL));

  paddle_left.x = WINDOW_WIDTH / 2 - PADDLE_WIDTH / 2;
  paddle_left.y = WINDOW_HEIGHT / 2;

  paddle_right.x = WINDOW_WIDTH / 2 + PADDLE_WIDTH / 2;
  paddle_right.y = WINDOW_HEIGHT / 2;

  ball.position.x = (WINDOW_WIDTH - BALL_RADIUS) / 2;
  ball.position.y = (WINDOW_HEIGHT - BALL_RADIUS) / 2;
  ball.velocity_x = (rand() % 2) - 1;
  ball.velocity_y = (rand() % 2) - 1;

  score_left = 0;
  score_right = 0;

  while (1) {
    printf("-------------------------\n");
    draw_paddle(paddle_left);
    draw_paddle(paddle_right);
    draw_ball(ball);
    draw_score(score_left, score_right);
    printf("-------------------------\n");

    update_ball(ball);

    if (ball.position.x < BALL_RADIUS + paddle_left.x) {
      ball.velocity_x = -ball.velocity_x;
      score_left++;
    } else if (ball.position.x > BALL_RADIUS + paddle_right.x) {
      ball.velocity_x = -ball.velocity_x;
      score_right++;
    }

    if (ball.position.y < BALL_RADIUS + paddle_left.y) {
      ball.velocity_y = -ball.velocity_y;
      score_left++;
    } else if (ball.position.y > BALL_RADIUS + paddle_right.y) {
      ball.velocity_y = -ball.velocity_y;
      score_right++;
    }

    printf("-------------------------\n");
    printf("Score Left: %d, Score Right: %d\n", score_left, score_right);
    printf("-------------------------\n");

    if (score_left >= 10 || score_right >= 10) {
      printf("Player %s wins!\n", (score_left >= 10? "Left" : "Right"));
      break;
    }
  }

  return 0;
}