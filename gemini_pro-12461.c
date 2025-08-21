//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  char grid[HEIGHT][WIDTH];
  int playerX, playerY;
  int invadersX, invadersY;
  int invadersDir = 1;
  int score = 0;
  int lives = 3;
  int gameOver = 0;

  srand(time(NULL));

  // Initialize the grid
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }

  // Initialize the player
  playerX = WIDTH / 2;
  playerY = HEIGHT - 1;
  grid[playerY][playerX] = '>';

  // Initialize the invaders
  invadersX = WIDTH / 2;
  invadersY = 0;
  grid[invadersY][invadersX] = 'A';

  // Main game loop
  while (!gameOver) {
    // Handle player input
    char input = getchar();
    switch (input) {
      case 'a':
        playerX--;
        break;
      case 'd':
        playerX++;
        break;
      case ' ':
        // Shoot a bullet
        for (int i = playerY - 1; i >= 0; i--) {
          if (grid[i][playerX] == ' ') {
            grid[i][playerX] = '|';
            break;
          }
        }
        break;
    }

    // Update the invaders
    invadersX += invadersDir;
    if (invadersX == 0 || invadersX == WIDTH - 1) {
      invadersDir *= -1;
      invadersY++;
    }
    grid[invadersY][invadersX] = 'A';

    // Check for collisions
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (grid[i][j] == '|' && grid[i - 1][j] == 'A') {
          // Bullet hit an invader
          grid[i][j] = ' ';
          grid[i - 1][j] = ' ';
          score++;
        } else if (grid[i][j] == 'A' && grid[i + 1][j] == '>') {
          // Invader hit the player
          lives--;
          grid[i][j] = ' ';
          grid[i + 1][j] = ' ';
        }
      }
    }

    // Check for game over
    if (lives == 0 || invadersY == HEIGHT - 1) {
      gameOver = 1;
    }

    // Draw the grid
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        printf("%c", grid[i][j]);
      }
      printf("\n");
    }

    // Display the score and lives
    printf("Score: %d\nLives: %d\n", score, lives);
  }

  // Game over message
  if (lives == 0) {
    printf("Game over! You lose.\n");
  } else {
    printf("Game over! You win!\n");
  }

  return 0;
}