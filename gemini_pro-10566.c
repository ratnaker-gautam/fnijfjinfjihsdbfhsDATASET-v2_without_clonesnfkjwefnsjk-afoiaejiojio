//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  char grid[HEIGHT][WIDTH];
  int ball_x = WIDTH / 2;
  int ball_y = HEIGHT / 2;
  int dx = 1;
  int dy = 1;
  int paddle_x = WIDTH / 2;

  // Initialize the grid
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }

  // Create the ball
  grid[ball_y][ball_x] = 'O';

  // Create the paddle
  grid[HEIGHT - 1][paddle_x] = '|';

  // Run the game loop
  while (1) {
    // Update the ball's position
    ball_x += dx;
    ball_y += dy;

    // Check if the ball has hit a wall
    if (ball_x == 0 || ball_x == WIDTH - 1) {
      dx *= -1;
    }
    if (ball_y == 0) {
      dy *= -1;
    }

    // Check if the ball has hit the paddle
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_x && ball_x <= paddle_x + 1) {
      dy *= -1;
    }

    // Check if the ball has hit the bottom of the screen
    if (ball_y == HEIGHT - 1) {
      // Game over!
      printf("Game over!\n");
      exit(0);
    }

    // Clear the screen
    system("clear");

    // Print the grid
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        printf("%c", grid[i][j]);
      }
      printf("\n");
    }

    // Get the user's input
    int key = getchar();

    // Update the paddle's position
    if (key == 'a' && paddle_x > 0) {
      paddle_x--;
    } else if (key == 'd' && paddle_x < WIDTH - 2) {
      paddle_x++;
    }

    // Update the grid
    grid[ball_y][ball_x] = ' ';
    grid[HEIGHT - 1][paddle_x] = '|';

    // Sleep for a bit
    usleep(100000);
  }

  return 0;
}