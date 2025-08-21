//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  char grid[HEIGHT][WIDTH];
  int paddle_x = WIDTH / 2, paddle_y = HEIGHT - 2;
  int ball_x = WIDTH / 2, ball_y = HEIGHT / 2;
  int ball_dx = 1, ball_dy = 1;
  int score = 0;

  // Initialize the grid
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }

  // Main game loop
  while (1) {
    // Clear the screen
    system("clear");

    // Draw the grid
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        printf("%c", grid[i][j]);
      }
      printf("\n");
    }

    // Update the ball position
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check if the ball has hit a wall
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
      ball_dx *= -1;
    }
    if (ball_y <= 0) {
      ball_dy *= -1;
    }

    // Check if the ball has hit the paddle
    if (ball_y == paddle_y && ball_x >= paddle_x - 3 && ball_x <= paddle_x + 3) {
      ball_dy *= -1;
      score++;
    }

    // Check if the ball has hit the bottom of the screen
    if (ball_y >= HEIGHT - 1) {
      printf("Game over! Score: %d\n", score);
      return 0;
    }

    // AI opponent
    if (ball_x < paddle_x) {
      paddle_x--;
    } else if (ball_x > paddle_x) {
      paddle_x++;
    }

    // Draw the paddle
    for (int i = paddle_y; i < paddle_y + 3; i++) {
      grid[i][paddle_x] = '|';
    }

    // Draw the ball
    grid[ball_y][ball_x] = 'O';

    // Wait for user input
    char input = getchar();

    // Move the paddle
    if (input == 'a' && paddle_x > 0) {
      paddle_x--;
    } else if (input == 'd' && paddle_x < WIDTH - 1) {
      paddle_x++;
    }
  }

  return 0;
}