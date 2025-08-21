//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  char grid[HEIGHT][WIDTH];
  int ball_x, ball_y;
  int dx, dy;

  // Initialize grid
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }

  // Initialize ball
  ball_x = WIDTH / 2;
  ball_y = HEIGHT - 2;
  dx = 1;
  dy = -1;

  // Main game loop
  while (1) {
    // Clear screen
    system("clear");

    // Draw grid
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        printf("%c", grid[i][j]);
      }
      printf("\n");
    }

    // Update ball position
    ball_x += dx;
    ball_y += dy;

    // Handle ball collisions
    if (ball_x < 0 || ball_x >= WIDTH) {
      dx = -dx;
    }
    if (ball_y < 0) {
      dy = -dy;
    }

    // Handle ball hitting a brick
    if (grid[ball_y][ball_x] == 'X') {
      dy = -dy;
      grid[ball_y][ball_x] = ' ';
    }

    // Handle ball hitting the player's paddle
    if (grid[HEIGHT - 1][ball_x] == '*') {
      dy = -dy;
    }

    // Check if the player has lost
    if (ball_y >= HEIGHT) {
      printf("You lose!\n");
      break;
    }

    // Update player's paddle position
    char c = getchar();
    if (c == 'a' && ball_x > 0) {
      grid[HEIGHT - 1][ball_x - 1] = '*';
      grid[HEIGHT - 1][ball_x] = ' ';
    } else if (c == 'd' && ball_x < WIDTH - 1) {
      grid[HEIGHT - 1][ball_x + 1] = '*';
      grid[HEIGHT - 1][ball_x] = ' ';
    }

    // Draw ball
    grid[ball_y][ball_x] = 'o';
  }

  return 0;
}