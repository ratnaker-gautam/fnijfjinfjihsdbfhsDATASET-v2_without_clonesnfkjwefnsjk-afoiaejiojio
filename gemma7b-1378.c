//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
  int x, y;
  int dx, dy;
} Ball;

Ball ball;

void initialize_ball() {
  ball.x = BOARD_SIZE / 2;
  ball.y = BOARD_SIZE - 1;
  ball.dx = 1;
  ball.dy = -1;
}

void draw_board() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == ball.x && y == ball.y) {
        printf("O ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void update_ball() {
  ball.x += ball.dx;
  ball.y += ball.dy;

  if (ball.x >= BOARD_SIZE - BALL_SIZE || ball.x <= BALL_SIZE - 1) {
    ball.dx *= -1;
  }

  if (ball.y <= 0) {
    ball.dy *= -1;
  }
}

int main() {
  initialize_ball();

  while (1) {
    draw_board();
    update_ball();

    if (ball.x == 0 || ball.x == BOARD_SIZE - BALL_SIZE) {
      break;
    }
  }

  draw_board();

  printf("GAME OVER!\n");

  return 0;
}