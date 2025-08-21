//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: lively
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALL_SIZE 10

struct Ball {
  int x;
  int y;
  int dx;
  int dy;
};

void drawBoard(struct Ball *ball) {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == ball->x && y == ball->y) {
        printf("O");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  struct Ball ball;
  ball.x = BOARD_SIZE / 2;
  ball.y = BOARD_SIZE - 1;
  ball.dx = 1;
  ball.dy = -1;

  srand(time(NULL));

  while (1) {
    drawBoard(&ball);

    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x >= BOARD_SIZE - BALL_SIZE || ball.x <= 0) {
      ball.dx *= -1;
    }

    if (ball.y <= 0) {
      ball.dy *= -1;
    }

    if (ball.x == BOARD_SIZE - BALL_SIZE && ball.y == 0) {
      drawBoard(&ball);
      printf("You win!");
      break;
    }

    sleep(0.1);
  }

  return 0;
}