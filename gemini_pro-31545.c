//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  srand(time(NULL));

  // Initialize the game state
  int player1_x = WIDTH / 2;
  int player1_y = HEIGHT / 2;
  int player2_x = WIDTH - 1;
  int player2_y = HEIGHT / 2;
  int ball_x = WIDTH / 2;
  int ball_y = HEIGHT / 2;
  int ball_dx = 1;
  int ball_dy = 1;

  // Main game loop
  while (1) {
    // Clear the screen
    system("clear");

    // Draw the game state
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        if (x == player1_x && y == player1_y) {
          printf("|");
        } else if (x == player2_x && y == player2_y) {
          printf("|");
        } else if (x == ball_x && y == ball_y) {
          printf("O");
        } else {
          printf(" ");
        }
      }
      printf("\n");
    }

    // Move the ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check for collisions
    if (ball_x == 0) {
      ball_dx = 1;
    } else if (ball_x == WIDTH - 1) {
      ball_dx = -1;
    }

    if (ball_y == 0) {
      ball_dy = 1;
    } else if (ball_y == HEIGHT - 1) {
      ball_dy = -1;
    }

    if (ball_x == player1_x && ball_y == player1_y) {
      ball_dx = 1;
    } else if (ball_x == player2_x && ball_y == player2_y) {
      ball_dx = -1;
    }

    // Move the AI opponent
    if (ball_y < player2_y) {
      player2_y--;
    } else if (ball_y > player2_y) {
      player2_y++;
    }

    // Check for a winner
    if (ball_x == 0 || ball_x == WIDTH - 1) {
      if (ball_dx == 1) {
        printf("Player 1 wins!\n");
      } else {
        printf("Player 2 wins!\n");
      }
      break;
    }
  }

  return 0;
}