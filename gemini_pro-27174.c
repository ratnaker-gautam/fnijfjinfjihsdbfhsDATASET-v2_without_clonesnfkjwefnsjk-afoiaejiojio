//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  // Initialize the game state
  char grid[HEIGHT][WIDTH];
  int player_x = WIDTH / 2;
  int player_y = HEIGHT - 1;
  int ball_x = WIDTH / 2;
  int ball_y = HEIGHT / 2;
  int ball_dx = 1;
  int ball_dy = 1;
  int score = 0;
  int ai_level = 1;
  int ai_delay = 100000;

  // Seed the random number generator
  srand(time(NULL));

  // Game loop
  while (1) {
    // Clear the screen
    system("clear");

    // Draw the grid
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        grid[y][x] = ' ';
      }
    }

    // Draw the player
    grid[player_y][player_x] = 'P';

    // Draw the ball
    grid[ball_y][ball_x] = 'O';

    // Draw the grid to the screen
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        printf("%c", grid[y][x]);
      }
      printf("\n");
    }

    // Get player input
    char c = getchar();
    if (c == 'a' && player_x > 0) {
      player_x--;
    } else if (c == 'd' && player_x < WIDTH - 1) {
      player_x++;
    }

    // Move the ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Bounce the ball off the walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
      ball_dx = -ball_dx;
    }
    if (ball_y <= 0) {
      ball_dy = -ball_dy;
    }

    // Bounce the ball off the player
    if (ball_y == player_y && ball_x >= player_x && ball_x <= player_x + 1) {
      ball_dy = -ball_dy;
      score++;
    }

    // Move the AI opponent
    if (ball_y > player_y + 1 && ai_level > 0) {
      player_y++;
    } else if (ball_y < player_y - 1 && ai_level > 0) {
      player_y--;
    }

    // Lose a life if the ball goes off the bottom of the screen
    if (ball_y >= HEIGHT) {
      printf("You lose!\n");
      return 0;
    }

    // Increase the difficulty of the AI opponent
    if (score % 10 == 0 && ai_level < 3) {
      ai_level++;
      ai_delay /= 2;
    }

    // Sleep for a while to slow down the game
    usleep(ai_delay);
  }

  return 0;
}