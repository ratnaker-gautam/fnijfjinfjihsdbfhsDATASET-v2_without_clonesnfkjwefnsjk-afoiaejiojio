//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: happy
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

Paddle player, ai;

void initialize_paddles() {
  player.x = BOARD_SIZE / 2 - PADDLE_SIZE / 2;
  player.y = BOARD_SIZE - PADDLE_SIZE - 1;
  player.speed_x = 0;
  player.speed_y = -1;

  ai.x = 0;
  ai.y = 0;
  ai.speed_x = 1;
  ai.speed_y = -1;
}

void update_paddles() {
  player.x += player.speed_x;
  player.y += player.speed_y;

  ai.x += ai.speed_x;
  ai.y += ai.speed_y;

  if (player.x >= BOARD_SIZE - PADDLE_SIZE) {
    player.speed_x = 0;
  } else if (player.x <= 0) {
    player.speed_x = 0;
  }

  if (player.y >= BOARD_SIZE - PADDLE_SIZE) {
    player.speed_y = 0;
  } else if (player.y <= 0) {
    player.speed_y = 0;
  }
}

void draw_paddles() {
  for (int i = player.x; i < player.x + PADDLE_SIZE; i++) {
    for (int j = player.y; j < player.y + PADDLE_SIZE; j++) {
      printf("X");
    }
  }

  for (int i = ai.x; i < ai.x + PADDLE_SIZE; i++) {
    for (int j = ai.y; j < ai.y + PADDLE_SIZE; j++) {
      printf("O");
    }
  }
}

int main() {
  initialize_paddles();

  while (1) {
    update_paddles();
    draw_paddles();

    if (ai.y == player.y) {
      ai.speed_y = -ai.speed_y;
    }

    if (player.y == 0) {
      player.speed_y = 1;
    }

    if (ai.x == player.x) {
      ai.speed_x = -ai.speed_x;
    }

    if (player.x == BOARD_SIZE - PADDLE_SIZE) {
      printf("GAME OVER!\n");
      break;
    }

    sleep(0.1);
  }

  return 0;
}