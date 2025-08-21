//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_WIDTH 8
#define BOARD_HEIGHT 6

typedef struct Paddle {
  int x;
  int y;
  int speed_x;
  int speed_y;
} Paddle;

Paddle p1;
Paddle p2;

void initialize_paddles() {
  p1.x = BOARD_WIDTH / 2 - 1;
  p1.y = BOARD_HEIGHT - 1;
  p1.speed_x = 0;
  p1.speed_y = -1;

  p2.x = BOARD_WIDTH / 2 + 1;
  p2.y = 0;
  p2.speed_x = 0;
  p2.speed_y = 1;
}

void update_paddles() {
  p1.x += p1.speed_x;
  p1.y += p1.speed_y;

  p2.x += p2.speed_x;
  p2.y += p2.speed_y;
}

void draw_board() {
  for (int y = 0; y < BOARD_HEIGHT; y++) {
    for (int x = 0; x < BOARD_WIDTH; x++) {
      if (x == p1.x && y == p1.y) {
        printf("P");
      } else if (x == p2.x && y == p2.y) {
        printf("P");
      } else {
        printf(".");
      }
    }

    printf("\n");
  }
}

int main() {
  initialize_paddles();

  while (1) {
    update_paddles();
    draw_board();

    if (p1.y == BOARD_HEIGHT - 1) {
      p1.speed_y = -1;
    } else if (p1.y == 0) {
      p1.speed_y = 1;
    }

    if (p2.y == BOARD_HEIGHT - 1) {
      p2.speed_y = -1;
    } else if (p2.y == 0) {
      p2.speed_y = 1;
    }

    if (p1.x == p2.x) {
      printf("Game Over!");
      break;
    }
  }

  return 0;
}