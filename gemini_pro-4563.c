//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  char grid[HEIGHT][WIDTH];
  int playerX, playerY;
  int invadersX[10], invadersY[10];
  int invaderCount = 10;
  int score = 0;
  int gameOver = 0;

  // Initialize the game
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }

  playerX = WIDTH / 2;
  playerY = HEIGHT - 1;

  for (int i = 0; i < invaderCount; i++) {
    invadersX[i] = rand() % WIDTH;
    invadersY[i] = rand() % (HEIGHT / 2);
  }

  // Game loop
  while (!gameOver) {
    // Draw the game
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (i == playerY && j == playerX) {
          grid[i][j] = 'P';
        } else if (i == invadersY[0] && j == invadersX[0]) {
          grid[i][j] = 'I';
        } else {
          grid[i][j] = ' ';
        }
      }
    }

    // Get input from the player
    char input;
    scanf(" %c", &input);

    // Move the player
    switch (input) {
      case 'a':
        if (playerX > 0) {
          playerX--;
        }
        break;
      case 'd':
        if (playerX < WIDTH - 1) {
          playerX++;
        }
        break;
      case 's':
        if (playerY > 0) {
          playerY--;
        }
        break;
      case 'w':
        if (playerY < HEIGHT - 1) {
          playerY++;
        }
        break;
      case 'q':
        gameOver = 1;
        break;
    }

    // Move the invaders
    for (int i = 0; i < invaderCount; i++) {
      if (invadersY[i] < HEIGHT - 1) {
        invadersY[i]++;
      } else {
        invadersX[i] = rand() % WIDTH;
        invadersY[i] = rand() % (HEIGHT / 2);
      }
    }

    // Check for collisions
    for (int i = 0; i < invaderCount; i++) {
      if (invadersY[i] == playerY && invadersX[i] == playerX) {
        gameOver = 1;
        break;
      }
    }

    // Check for wins
    if (invaderCount == 0) {
      gameOver = 1;
      printf("You win!\n");
    }

    // Update the score
    score += 10;

    // Print the game
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        printf("%c", grid[i][j]);
      }
      printf("\n");
    }

    printf("Score: %d\n", score);
  }

  return 0;
}