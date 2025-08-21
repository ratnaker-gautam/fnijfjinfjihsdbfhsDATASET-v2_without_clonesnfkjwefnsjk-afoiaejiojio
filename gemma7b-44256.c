//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 10

#define BALL_SIZE 5

void draw_paddle(int x, int y, int w, int h) {
  for (int i = x; i < x + w; i++) {
    for (int j = y; j < y + h; j++) {
      printf("%c", '*');
    }
  }
  printf("\n");
}

void draw_ball(int x, int y) {
  printf("%c", 'O');
  printf("%c", 'O');
  printf("%c", 'O');
  printf("(%d, %d)\n", x, y);
}

int main() {
  srand(time(NULL));

  int x_paddle1 = 10;
  int y_paddle1 = HEIGHT - 10;
  int x_paddle2 = WIDTH - 10 - PADDLE_WIDTH;
  int y_paddle2 = HEIGHT - 10 - PADDLE_HEIGHT;

  int x_ball = WIDTH / 2;
  int y_ball = HEIGHT / 2;

  int direction = rand() % 2 ? -1 : 1;

  while (1) {
    draw_paddle(x_paddle1, y_paddle1, PADDLE_WIDTH, PADDLE_HEIGHT);
    draw_paddle(x_paddle2, y_paddle2, PADDLE_WIDTH, PADDLE_HEIGHT);
    draw_ball(x_ball, y_ball);

    if (x_ball < 0 || x_ball >= WIDTH) {
      direction *= -1;
    }

    if (y_ball < 0) {
      y_ball = 0;
    } else if (y_ball >= HEIGHT) {
      printf("Game Over!\n");
      break;
    }

    x_ball += direction;
    y_ball++;

    sleep(0.1);
  }

  return 0;
}