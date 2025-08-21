//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: decentralized
#include "stdio.h"
#include "stdlib.h"

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
  int x;
  int y;
  int dx;
  int dy;
} Ball;

Ball ball;

void draw_board() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == ball.x && y == ball.y) {
        printf("O ");
      } else {
        printf("- ");
      }
    }
    printf("\n");
  }
}

void update_ball() {
  ball.x += ball.dx;
  ball.y += ball.dy;

  if (ball.x >= BOARD_SIZE - BALL_SIZE || ball.x <= 0) {
    ball.dx *= -1;
  }

  if (ball.y >= BOARD_SIZE - BALL_SIZE || ball.y <= 0) {
    ball.dy *= -1;
  }
}

int main() {
  ball.x = 2;
  ball.y = 2;
  ball.dx = 1;
  ball.dy = 1;

  draw_board();

  while (1) {
    update_ball();
    draw_board();

    if (ball.x == 0 || ball.x == BOARD_SIZE - BALL_SIZE) {
      printf("Game Over!\n");
      break;
    }
  }

  return 0;
}