//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 5
#define BALL_SIZE 5

typedef struct Ball {
  int x, y;
  char direction;
} Ball;

Ball ball;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == ball.x && y == ball.y) {
        printf("O ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void move_ball() {
  switch (ball.direction) {
    case 'w':
      ball.y--;
      break;
    case 'a':
      ball.x--;
      break;
    case 's':
      ball.y++;
      break;
    case 'd':
      ball.x++;
      break;
  }
}

void check_boundaries() {
  if (ball.x < 0) {
    ball.direction = 'a';
  }
  if (ball.x >= MAP_SIZE - 1) {
    ball.direction = 'd';
  }
  if (ball.y < 0) {
    ball.direction = 'w';
  }
  if (ball.y >= MAP_SIZE - 1) {
    ball.direction = 's';
  }
}

int main() {
  ball.x = MAP_SIZE / 2;
  ball.y = MAP_SIZE / 2;
  ball.direction = 'w';

  while (1) {
    draw_map();
    move_ball();
    check_boundaries();

    if (ball.x == MAP_SIZE - 1 && ball.y == MAP_SIZE - 1) {
      printf("You win!");
      break;
    }
  }

  return 0;
}