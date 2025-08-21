//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 21
#define PADDLE_SIZE 5

typedef struct Paddle {
  int x;
  int y;
  int direction;
} Paddle;

Paddle p1;
Paddle p2;

void initializePaddles() {
  p1.x = 10;
  p1.y = BOARD_SIZE / 2 - PADDLE_SIZE / 2;
  p1.direction = 0;

  p2.x = BOARD_SIZE - 10 - PADDLE_SIZE;
  p2.y = BOARD_SIZE / 2 - PADDLE_SIZE / 2;
  p2.direction = 1;
}

void movePaddles() {
  switch (p1.direction) {
    case 0:
      p1.y--;
      break;
    case 1:
      p1.y++;
      break;
  }

  switch (p2.direction) {
    case 0:
      p2.y--;
      break;
    case 1:
      p2.y++;
      break;
  }
}

void drawBoard() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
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
  initializePaddles();

  while (1) {
    movePaddles();
    drawBoard();

    if (p1.y == 0 || p1.y == BOARD_SIZE - 1) {
      p1.direction = -p1.direction;
    }

    if (p2.y == 0 || p2.y == BOARD_SIZE - 1) {
      p2.direction = -p2.direction;
    }

    if (p1.x == p2.x) {
      printf("Game Over!");
      break;
    }
  }

  return 0;
}