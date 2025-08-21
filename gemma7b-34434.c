//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 21

typedef struct Paddle {
  int x;
  int y;
  int speed;
} Paddle;

Paddle player1;
Paddle player2;

void initializePaddles() {
  player1.x = 0;
  player1.y = BOARD_SIZE / 2 - 1;
  player1.speed = 1;

  player2.x = BOARD_SIZE - 1;
  player2.y = BOARD_SIZE / 2 - 1;
  player2.speed = -1;
}

void movePaddles() {
  if (player1.y < 0) {
    player1.speed = 1;
  } else if (player1.y >= BOARD_SIZE - 1) {
    player1.speed = -1;
  } else {
    player1.speed = 0;
  }

  if (player2.y < 0) {
    player2.speed = 1;
  } else if (player2.y >= BOARD_SIZE - 1) {
    player2.speed = -1;
  } else {
    player2.speed = 0;
  }
}

void drawBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (i == player1.y && j == player1.x) {
        printf("P");
      } else if (i == player2.y && j == player2.x) {
        printf("p");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  initializePaddles();

  int game_on = 1;
  while (game_on) {
    movePaddles();
    drawBoard();

    if (player1.x == player2.x) {
      game_on = 0;
    }
  }

  return 0;
}