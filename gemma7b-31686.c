//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_Y 10
#define PADDLE_WIDTH 20
#define BALL_SIZE 10

#define LEFT_WALL 0
#define RIGHT_WALL 1

void draw_paddle(int x, int y) {
  for (int i = x - PADDLE_WIDTH / 2; i <= x + PADDLE_WIDTH / 2; i++) {
    for (int j = y; j <= y + MAX_PADDLE_Y; j++) {
      printf("%c", '*');
    }
    printf("\n");
  }
}

void draw_ball(int x, int y) {
  printf("%c", '*');
  printf("(");
  printf("%d", x);
  printf(",");
  printf("%d", y);
  printf(")\n");
}

int main() {
  srand(time(NULL));

  int paddle_x = 50;
  int paddle_y = MAX_PADDLE_Y / 2;

  int ball_x = rand() % RIGHT_WALL;
  int ball_y = rand() % MAX_PADDLE_Y;

  int direction = rand() % 2;

  while (1) {
    draw_paddle(paddle_x, paddle_y);
    draw_ball(ball_x, ball_y);

    if (ball_x == LEFT_WALL || ball_x == RIGHT_WALL) {
      direction *= -1;
    }

    ball_x += direction;
    ball_y++;

    if (ball_y >= MAX_PADDLE_Y) {
      printf("Game Over!\n");
      break;
    }

    sleep(0.1);
  }

  return 0;
}