//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  char grid[HEIGHT][WIDTH];
  int playerX = WIDTH / 2;
  int playerY = HEIGHT - 1;
  int enemyX = WIDTH / 2;
  int enemyY = 0;
  int score = 0;
  int lives = 3;
  int gameOver = 0;

  srand(time(NULL));

  while (!gameOver) {
    // Clear the screen
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        grid[y][x] = ' ';
      }
    }

    // Draw the player
    grid[playerY][playerX] = '>';

    // Draw the enemy
    grid[enemyY][enemyX] = 'O';

    // Draw the grid
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        printf("%c", grid[y][x]);
      }
      printf("\n");
    }

    // Get input from the player
    char input;
    scanf(" %c", &input);

    // Move the player
    switch (input) {
      case 'a':
        playerX--;
        break;
      case 'd':
        playerX++;
        break;
      case ' ':
        // Fire a bullet
        break;
    }

    // Move the enemy
    enemyX += rand() % 3 - 1;
    if (enemyX < 0) {
      enemyX = 0;
    } else if (enemyX >= WIDTH) {
      enemyX = WIDTH - 1;
    }

    // Check for collisions
    if (grid[playerY][playerX] == 'O') {
      lives--;
      if (lives <= 0) {
        gameOver = 1;
      }
    }

    if (grid[enemyY][enemyX] == '>') {
      score++;
    }

    // Update the score
    printf("Score: %d\n", score);

    // Update the lives
    printf("Lives: %d\n", lives);
  }

  return 0;
}