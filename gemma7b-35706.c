//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
  int x;
  int y;
  int dx;
  int dy;
} Ball;

Ball ball;

void initialize_ball() {
  ball.x = BOARD_SIZE / 2;
  ball.y = BOARD_SIZE - 1;
  ball.dx = rand() % 2 - 1;
  ball.dy = -1;
}

void move_ball() {
  ball.x += ball.dx * 5;
  ball.y -= ball.dy * 5;

  if (ball.x < 0 || ball.x >= BOARD_SIZE) {
    ball.dx *= -1;
  }

  if (ball.y < 0) {
    ball.dy *= -1;
  }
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

int main() {
  initialize_ball();

  while (1) {
    move_ball();
    draw_board();

    if (ball.y >= BOARD_SIZE - 1) {
      printf("Game Over!");
      break;
    }
  }

  return 0;
}