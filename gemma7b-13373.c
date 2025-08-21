//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 21
#define PADDLE_SIZE 10

typedef struct Paddle {
  int x;
  int y;
  int speed_x;
  int speed_y;
} Paddle;

Paddle player;
Paddle ai;

void initialize_paddles() {
  player.x = BOARD_SIZE / 2 - PADDLE_SIZE / 2;
  player.y = BOARD_SIZE - PADDLE_SIZE;
  player.speed_x = 0;
  player.speed_y = -1;

  ai.x = 0;
  ai.y = PADDLE_SIZE;
  ai.speed_x = 1;
  ai.speed_y = 0;
}

void move_paddles() {
  player.x += player.speed_x;
  player.y += player.speed_y;

  ai.x += ai.speed_x;
  ai.y += ai.speed_y;
}

void draw_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (i == player.x && j == player.y) {
        printf("P");
      } else if (i == ai.x && j == ai.y) {
        printf("A");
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
    move_paddles();
    draw_board();

    if (player.x >= BOARD_SIZE - PADDLE_SIZE || player.x <= 0) {
      player.speed_x *= -1;
    }

    if (player.y <= 0) {
      player.speed_y *= -1;
    }

    if (ai.x >= BOARD_SIZE - PADDLE_SIZE || ai.x <= 0) {
      ai.speed_x *= -1;
    }

    if (ai.y >= BOARD_SIZE - PADDLE_SIZE) {
      ai.speed_y *= -1;
    }

    if (player.x == ai.x && player.y == ai.y) {
      break;
    }
  }

  printf("Game Over!");

  return 0;
}