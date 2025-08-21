//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: automated
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

int maze[WIDTH][HEIGHT];

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Initialize maze
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze[i][j] = 0;
    }
  }

  // Create starting point
  maze[0][0] = 1;

  // Generate maze
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (maze[i][j] == 0) {
        // Get list of adjacent cells
        int adjacent[4];
        int numAdjacent = 0;
        if (i > 0 && maze[i - 1][j] == 1) {
          adjacent[numAdjacent++] = (i - 1) * WIDTH + j;
        }
        if (i < WIDTH - 1 && maze[i + 1][j] == 1) {
          adjacent[numAdjacent++] = (i + 1) * WIDTH + j;
        }
        if (j > 0 && maze[i][j - 1] == 1) {
          adjacent[numAdjacent++] = i * WIDTH + (j - 1);
        }
        if (j < HEIGHT - 1 && maze[i][j + 1] == 1) {
          adjacent[numAdjacent++] = i * WIDTH + (j + 1);
        }

        // Choose a random adjacent cell
        if (numAdjacent > 0) {
          int index = rand() % numAdjacent;
          int adjacentCell = adjacent[index];

          // Connect the cells
          maze[i][j] = 1;
          maze[adjacentCell / WIDTH][adjacentCell % WIDTH] = 1;
        }
      }
    }
  }

  // Print maze
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }

  return 0;
}