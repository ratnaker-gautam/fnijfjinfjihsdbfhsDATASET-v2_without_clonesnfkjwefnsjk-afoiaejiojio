//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  int grid[HEIGHT][WIDTH];
  int ball_x, ball_y, ball_dx, ball_dy;
  int paddle_x, paddle_width;
  int score;

  // Initialize the game
  srand(time(NULL));
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      grid[y][x] = 0;
    }
  }
  ball_x = WIDTH / 2;
  ball_y = HEIGHT - 2;
  ball_dx = 1;
  ball_dy = -1;
  paddle_x = WIDTH / 2;
  paddle_width = 5;
  score = 0;

  // Game loop
  while (1) {
    // Update the ball's position
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check for collisions with the walls
    if (ball_x < 0 || ball_x >= WIDTH) {
      ball_dx = -ball_dx;
    }
    if (ball_y < 0) {
      ball_dy = -ball_dy;
    }

    // Check for collisions with the paddle
    if (ball_y >= HEIGHT - 2 &&
        ball_x >= paddle_x && ball_x < paddle_x + paddle_width) {
      ball_dy = -ball_dy;
    }

    // Check for collisions with the bricks
    for (int y = 0; y < HEIGHT - 2; y++) {
      for (int x = 0; x < WIDTH; x++) {
        if (grid[y][x] && ball_x >= x && ball_x < x + 1 && ball_y >= y && ball_y < y + 1) {
          grid[y][x] = 0;
          ball_dy = -ball_dy;
          score++;
        }
      }
    }

    // Check if the player has lost
    if (ball_y >= HEIGHT) {
      printf("Game over! Score: %d\n", score);
      break;
    }

    // Check if the player has won
    int bricks_remaining = 0;
    for (int y = 0; y < HEIGHT - 2; y++) {
      for (int x = 0; x < WIDTH; x++) {
        bricks_remaining += grid[y][x];
      }
    }
    if (bricks_remaining == 0) {
      printf("You win! Score: %d\n", score);
      break;
    }

    // Draw the game
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        if (grid[y][x]) {
          printf("#");
        } else if (y == ball_y && x == ball_x) {
          printf("O");
        } else if (y == HEIGHT - 1) {
          if (x >= paddle_x && x < paddle_x + paddle_width) {
            printf("=");
          } else {
            printf(" ");
          }
        } else {
          printf(" ");
        }
      }
      printf("\n");
    }

    // Get player input
    char input;
    scanf(" %c", &input);
    switch (input) {
      case 'a':
      case 'A':
        paddle_x--;
        break;
      case 'd':
      case 'D':
        paddle_x++;
        break;
      case 'q':
      case 'Q':
        exit(0);
        break;
    }

    // Clamp the paddle's position
    if (paddle_x < 0) {
      paddle_x = 0;
    } else if (paddle_x + paddle_width >= WIDTH) {
      paddle_x = WIDTH - paddle_width;
    }
  }

  return 0;
}