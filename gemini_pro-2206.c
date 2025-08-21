//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480

int main() {
  srand(time(NULL));

  // Initialize the ball
  float bx = WIDTH / 2, by = HEIGHT / 2;
  float bvx = -5, bvy = 5;

  // Initialize the paddles
  float px = 10, py = HEIGHT / 2;
  float ox = WIDTH - 10, oy = HEIGHT / 2;

  // Initialize the scores
  int ps = 0, os = 0;

  // Main game loop
  while (1) {
    // Update the ball's position
    bx += bvx;
    by += bvy;

    // Check if the ball has hit the left or right wall
    if (bx < 0 || bx > WIDTH) {
      bvx = -bvx;
    }

    // Check if the ball has hit the top or bottom wall
    if (by < 0 || by > HEIGHT) {
      bvy = -bvy;
    }

    // Check if the ball has hit the left paddle
    if (bx < px + 10 && by > py && by < py + 100) {
      bvx = -bvx;
    }

    // Check if the ball has hit the right paddle
    if (bx > ox - 10 && by > oy && by < oy + 100) {
      bvx = -bvx;
    }

    // Check if the player has scored a point
    if (bx < 0) {
      ps++;
    }

    // Check if the opponent has scored a point
    if (bx > WIDTH) {
      os++;
    }

    // Update the paddles' positions
    py = by - 50;
    oy = by - 50;

    // Draw the game
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (j == (int)bx && i == (int)by) {
          printf("O");
        } else if (j == (int)px && (i >= (int)py && i < (int)py + 100)) {
          printf("|");
        } else if (j == (int)ox && (i >= (int)oy && i < (int)oy + 100)) {
          printf("|");
        } else {
          printf(" ");
        }
      }
      printf("\n");
    }

    // Print the scores
    printf("\nPlayer: %d", ps);
    printf("  Opponent: %d", os);

    // Check if the game is over
    if (ps == 10 || os == 10) {
      break;
    }
  }

  // Print the winner
  if (ps == 10) {
    printf("\nPlayer wins!");
  } else {
    printf("\nOpponent wins!");
  }

  return 0;
}