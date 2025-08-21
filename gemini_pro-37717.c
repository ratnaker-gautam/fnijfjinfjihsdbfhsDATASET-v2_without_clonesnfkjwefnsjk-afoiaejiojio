//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  // Initialize the game state
  int ballX = WIDTH / 2;
  int ballY = HEIGHT / 2;
  int ballVX = 1;
  int ballVY = 1;
  int player1Y = HEIGHT / 2;
  int player2Y = HEIGHT / 2;
  int score1 = 0;
  int score2 = 0;
  int winner = 0;

  // Initialize the random number generator
  srand(time(NULL));

  // Main game loop
  while (!winner) {
    // Clear the screen
    printf("\033[2J");

    // Draw the borders
    for (int i = 0; i < HEIGHT; i++) {
      printf("=");
    }
    printf("\n");

    // Draw the ball
    printf("O");
    for (int i = 1; i < ballX; i++) {
      printf(" ");
    }
    printf("X");
    for (int i = ballX + 1; i < WIDTH; i++) {
      printf(" ");
    }
    printf("\n");

    // Draw the paddles
    printf("|");
    for (int i = 0; i < player1Y; i++) {
      printf(" ");
    }
    printf("I");
    for (int i = player1Y + 1; i < HEIGHT; i++) {
      printf(" ");
    }
    printf("|\n");

    printf("|");
    for (int i = 0; i < player2Y; i++) {
      printf(" ");
    }
    printf("I");
    for (int i = player2Y + 1; i < HEIGHT; i++) {
      printf(" ");
    }
    printf("|\n");

    // Draw the scores
    printf("Score1: %d\n", score1);
    printf("Score2: %d\n", score2);

    // Update the ball's position
    ballX += ballVX;
    ballY += ballVY;

    // Check if the ball has hit a wall
    if (ballX <= 0 || ballX >= WIDTH - 1) {
      ballVX = -ballVX;
    }
    if (ballY <= 0 || ballY >= HEIGHT - 1) {
      ballVY = -ballVY;
    }

    // Check if the ball has hit a paddle
    if (ballX == 0 && ballY >= player1Y && ballY <= player1Y + 2) {
      ballVX = -ballVX;
    }
    if (ballX == WIDTH - 1 && ballY >= player2Y && ballY <= player2Y + 2) {
      ballVX = -ballVX;
    }

    // Check if a player has scored
    if (ballX <= 0) {
      score2++;
    }
    if (ballX >= WIDTH - 1) {
      score1++;
    }

    // Check if a player has won
    if (score1 == 10 || score2 == 10) {
      winner = 1;
    }

    // Update the paddles' positions
    player1Y += (ballY - player1Y) / 2;
    player2Y += (ballY - player2Y) / 2;

    // Sleep for a bit
    usleep(30000);
  }

  // Print the winner
  printf("Player %d wins!\n", winner);

  return 0;
}