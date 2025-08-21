//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the game board
  char board[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = ' ';
    }
  }

  // Create the player paddle
  int playerPaddleY = HEIGHT / 2;

  // Create the AI opponent paddle
  int aiPaddleY = HEIGHT / 2;

  // Create the ball
  int ballX = WIDTH / 2;
  int ballY = HEIGHT / 2;
  int ballDX = 1;
  int ballDY = 1;

  // Main game loop
  while (1) {
    // Clear the screen
    system("clear");

    // Draw the game board
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        printf("%c", board[i][j]);
      }
      printf("\n");
    }

    // Move the player paddle
    char input = getchar();
    if (input == 'w' && playerPaddleY > 0) {
      playerPaddleY--;
    } else if (input == 's' && playerPaddleY < HEIGHT - 1) {
      playerPaddleY++;
    }

    // Move the AI opponent paddle
    if (ballY > aiPaddleY) {
      aiPaddleY++;
    } else if (ballY < aiPaddleY) {
      aiPaddleY--;
    }

    // Move the ball
    ballX += ballDX;
    ballY += ballDY;

    // Check for collisions with the left and right walls
    if (ballX == 0 || ballX == WIDTH - 1) {
      ballDX = -ballDX;
    }

    // Check for collisions with the top and bottom walls
    if (ballY == 0 || ballY == HEIGHT - 1) {
      ballDY = -ballDY;
    }

    // Check for collisions with the player paddle
    if (ballX == 0 && ballY >= playerPaddleY && ballY <= playerPaddleY + 2) {
      ballDX = -ballDX;
    }

    // Check for collisions with the AI opponent paddle
    if (ballX == WIDTH - 1 && ballY >= aiPaddleY && ballY <= aiPaddleY + 2) {
      ballDX = -ballDX;
    }

    // Update the game board
    board[playerPaddleY][0] = '|';
    board[playerPaddleY + 1][0] = '|';
    board[playerPaddleY + 2][0] = '|';
    board[aiPaddleY][WIDTH - 1] = '|';
    board[aiPaddleY + 1][WIDTH - 1] = '|';
    board[aiPaddleY + 2][WIDTH - 1] = '|';
    board[ballY][ballX] = 'O';
  }

  return 0;
}