//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 5
#define BALL_SIZE 5

typedef struct Ball {
  int x, y;
  int dx, dy;
} Ball;

Ball ball;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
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

  if (ball.x >= MAP_SIZE - BALL_SIZE || ball.x <= 0) {
    ball.dx *= -1;
  }

  if (ball.y >= MAP_SIZE - BALL_SIZE || ball.y <= 0) {
    ball.dy *= -1;
  }
}

int main() {
  ball.x = 2;
  ball.y = 2;
  ball.dx = 1;
  ball.dy = 1;

  draw_map();

  while (1) {
    update_ball();
    draw_map();

    if (ball.x == MAP_SIZE - BALL_SIZE || ball.x == 0) {
      printf("Game Over!\n");
      break;
    }
  }

  return 0;
}