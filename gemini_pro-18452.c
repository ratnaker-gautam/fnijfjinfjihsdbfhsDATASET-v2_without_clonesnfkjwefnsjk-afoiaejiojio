//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  int grid[HEIGHT][WIDTH];
  int playerX = WIDTH / 2;
  int playerY = HEIGHT - 1;
  int score = 0;

  // Initialize the grid
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = 0;
    }
  }

  // Place the player in the center of the bottom row
  grid[playerY][playerX] = 1;

  // Place the invaders in random locations
  for (int i = 0; i < 10; i++) {
    int x = rand() % WIDTH;
    int y = rand() % (HEIGHT - 1);
    grid[y][x] = 2;
  }

  // Main game loop
  while (1) {
    // Move the player
    char c = getchar();
    if (c == 'a' && playerX > 0) {
      grid[playerY][playerX] = 0;
      playerX--;
      grid[playerY][playerX] = 1;
    } else if (c == 'd' && playerX < WIDTH - 1) {
      grid[playerY][playerX] = 0;
      playerX++;
      grid[playerY][playerX] = 1;
    }

    // Move the invaders
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (grid[i][j] == 2) {
          if (rand() % 10 == 0) {
            if (i + 1 < HEIGHT && grid[i + 1][j] == 0) {
              grid[i][j] = 0;
              grid[i + 1][j] = 2;
            }
          }
        }
      }
    }

    // Check for collisions
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (grid[i][j] == 1 && grid[i][j] == 2) {
          score++;
          grid[i][j] = 0;
        }
      }
    }

    // Print the grid
    printf("\033[2J");  // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (grid[i][j] == 0) {
          printf(" ");
        } else if (grid[i][j] == 1) {
          printf("A");
        } else if (grid[i][j] == 2) {
          printf("X");
        }
      }
      printf("\n");
    }

    // Print the score
    printf("Score: %d\n", score);

    // Check if the player has lost
    if (grid[0][0] == 2) {
      printf("Game over!\n");
      break;
    }
  }

  return 0;
}