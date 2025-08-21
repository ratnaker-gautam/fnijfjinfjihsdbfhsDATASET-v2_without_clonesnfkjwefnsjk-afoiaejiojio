//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: peaceful
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int main() {
  // create paddles
  int paddles[2] = {1, 1};
  int score[2] = {0, 0};

  // create ball
  int ball = 3;

  // set paddle positions
  int paddle1 = 1;
  int paddle2 = 1;

  // set ball position
  int ballX = 1;
  int ballY = 1;

  // game loop
  while (true) {
    // check for collisions
    if (ballX == paddle1 && ballY == paddles[0]) {
      // paddle1 hits ball
      ballX = 2;
      ballY = 2;
      score[1]++;
    } else if (ballX == paddle2 && ballY == paddles[1]) {
      // paddle2 hits ball
      ballX = 2;
      ballY = 2;
      score[0]++;
    }

    // move ball
    if (ballX == 2 || ballY == 2) {
      ballX = 3;
      ballY = 3;
    } else {
      ballX++;
      ballY++;
    }

    // move paddles
    if (paddle1 == 2) {
      paddle1 = 1;
    } else {
      paddle1++;
    }
    if (paddle2 == 2) {
      paddle2 = 1;
    } else {
      paddle2++;
    }

    // check for end of game
    if (score[0] == 11 || score[1] == 11) {
      printf("Player %d wins!\n", score[0] == 11? 1 : 0);
      break;
    }

    // pause
    printf(".");
    fflush(stdout);
  }

  return 0;
}