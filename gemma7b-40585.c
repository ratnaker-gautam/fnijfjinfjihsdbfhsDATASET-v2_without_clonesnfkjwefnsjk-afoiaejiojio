//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 10

#define BALL_SIZE 5

void draw_paddle(int x, int y) {
  for (int i = x - PADDLE_WIDTH / 2; i <= x + PADDLE_WIDTH / 2; i++) {
    for (int j = y - PADDLE_HEIGHT / 2; j <= y + PADDLE_HEIGHT / 2; j++) {
      printf("%c ", '*');
    }
    printf("\n");
  }
}

void draw_ball(int x, int y) {
  printf("%c ", '*');
  printf("%c ", '*');
  printf("(");
  printf("%d", x);
  printf(", ");
  printf("%d", y);
  printf(")");
  printf("\n");
}

int main() {
  srand(time(NULL));

  int x_paddle1 = WIDTH / 2 - PADDLE_WIDTH / 2;
  int y_paddle1 = HEIGHT - PADDLE_HEIGHT - 1;
  int x_paddle2 = WIDTH - PADDLE_WIDTH / 2 - 1;
  int y_paddle2 = HEIGHT / 2 - PADDLE_HEIGHT / 2;

  int ball_x = WIDTH / 2;
  int ball_y = HEIGHT / 2;

  int direction = rand() % 2 ? -1 : 1;

  while (1) {
    draw_paddle(x_paddle1, y_paddle1);
    draw_paddle(x_paddle2, y_paddle2);
    draw_ball(ball_x, ball_y);

    if (ball_x + direction < 0 || ball_x + direction > WIDTH) {
      direction *= -1;
    }

    if (ball_y + direction < 0 || ball_y + direction > HEIGHT) {
      direction *= -1;
    }

    ball_x += direction;
    ball_y += direction;

    if (ball_x == x_paddle1 && ball_y == y_paddle1) {
      printf("Player 1 wins!\n");
      break;
    } else if (ball_x == x_paddle2 && ball_y == y_paddle2) {
      printf("Player 2 wins!\n");
      break;
    }

    sleep(0.1);
  }

  return 0;
}