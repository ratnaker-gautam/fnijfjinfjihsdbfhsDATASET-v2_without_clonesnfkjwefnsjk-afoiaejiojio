//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 10

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create the game board
  char board[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = ' ';
    }
  }

  // Create the ball
  int ballX = WIDTH / 2;
  int ballY = HEIGHT - 2;
  int ballDX = 1;
  int ballDY = -1;

  // Create the paddle
  int paddleX = WIDTH / 2 - PADDLE_WIDTH / 2;
  int paddleY = HEIGHT - 1;

  // Create the bricks
  int bricks[10][5];
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 5; j++) {
      bricks[i][j] = 1;
    }
  }

  // Main game loop
  while (1) {
    // Update the ball position
    ballX += ballDX;
    ballY += ballDY;

    // Check for collisions with the walls
    if (ballX < 0 || ballX >= WIDTH) {
      ballDX = -ballDX;
    }
    if (ballY < 0) {
      ballDY = -ballDY;
    }

    // Check for collisions with the paddle
    if (ballX >= paddleX && ballX <= paddleX + PADDLE_WIDTH && ballY == paddleY) {
      ballDY = -ballDY;
    }

    // Check for collisions with the bricks
    for (int i = 0; i < 10; i++) {
      for (int j = 0; j < 5; j++) {
        if (bricks[i][j] == 1 && ballX >= i * 8 && ballX <= i * 8 + 8 && ballY == j * 2) {
          ballDY = -ballDY;
          bricks[i][j] = 0;
        }
      }
    }

    // Check if the player has won
    int allBricksBroken = 1;
    for (int i = 0; i < 10; i++) {
      for (int j = 0; j < 5; j++) {
        if (bricks[i][j] == 1) {
          allBricksBroken = 0;
        }
      }
    }
    if (allBricksBroken) {
      printf("You win!\n");
      break;
    }

    // Draw the game board
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
          printf("#");
        } else if (i == ballY && j == ballX) {
          printf("O");
        } else if (i == paddleY && j >= paddleX && j <= paddleX + PADDLE_WIDTH) {
          printf("=");
        } else if (bricks[j / 8][i / 2] == 1) {
          printf("X");
        } else {
          printf(" ");
        }
      }
      printf("\n");
    }

    // Get input from the player
    char input;
    scanf(" %c", &input);

    // Move the paddle
    if (input == 'a' && paddleX > 0) {
      paddleX--;
    } else if (input == 'd' && paddleX < WIDTH - PADDLE_WIDTH) {
      paddleX++;
    }
  }

  return 0;
}