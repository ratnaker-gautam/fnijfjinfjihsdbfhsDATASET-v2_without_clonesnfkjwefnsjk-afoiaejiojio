//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  int grid[HEIGHT][WIDTH];
  int playerX = WIDTH / 2;
  int playerY = HEIGHT - 1;
  int invadersX[10];
  int invadersY[10];
  int invadersDir = 1;
  int invadersSpeed = 1;
  int bulletsX[10];
  int bulletsY[10];
  int bulletsDir = -1;
  int bulletsSpeed = 2;
  int score = 0;

  // Initialize the grid
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = 0;
    }
  }

  // Place the player
  grid[playerY][playerX] = 1;

  // Place the invaders
  for (int i = 0; i < 10; i++) {
    invadersX[i] = i * 8;
    invadersY[i] = 2;
  }

  // Main game loop
  while (1) {
    // Move the invaders
    for (int i = 0; i < 10; i++) {
      invadersX[i] += invadersDir * invadersSpeed;
      if (invadersX[i] < 0 || invadersX[i] > WIDTH - 1) {
        invadersDir *= -1;
      }
    }

    // Move the bullets
    for (int i = 0; i < 10; i++) {
      bulletsY[i] += bulletsDir * bulletsSpeed;
      if (bulletsY[i] < 0 || bulletsY[i] > HEIGHT - 1) {
        bulletsY[i] = -1;
      }
    }

    // Check for collisions
    for (int i = 0; i < 10; i++) {
      if (grid[invadersY[i]][invadersX[i]] == 1) {
        // The player has been hit
        printf("Game over! Score: %d\n", score);
        return 0;
      }
      if (grid[bulletsY[i]][bulletsX[i]] == 2) {
        // An invader has been hit
        score += 100;
        grid[invadersY[i]][invadersX[i]] = 0;
        bulletsY[i] = -1;
      }
    }

    // Draw the grid
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (grid[i][j] == 0) {
          printf(" ");
        } else if (grid[i][j] == 1) {
          printf("@");
        } else if (grid[i][j] == 2) {
          printf("O");
        }
      }
      printf("\n");
    }

    // Get input from the player
    char input;
    scanf(" %c", &input);

    // Move the player
    if (input == 'a' && playerX > 0) {
      grid[playerY][playerX] = 0;
      playerX--;
      grid[playerY][playerX] = 1;
    } else if (input == 'd' && playerX < WIDTH - 1) {
      grid[playerY][playerX] = 0;
      playerX++;
      grid[playerY][playerX] = 1;
    }

    // Fire a bullet
    if (input == ' ') {
      for (int i = 0; i < 10; i++) {
        if (bulletsY[i] == -1) {
          bulletsX[i] = playerX;
          bulletsY[i] = playerY - 1;
          break;
        }
      }
    }
  }

  return 0;
}