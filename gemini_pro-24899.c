//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS];

void generateMaze() {
  int i, j;

  // Initialize the maze
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      maze[i][j] = 0;
    }
  }

  // Set the starting point
  maze[0][0] = 1;

  // Generate the maze
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      if (maze[i][j] == 1) {
        // Check the north, east, south, and west cells
        if (i > 0 && maze[i - 1][j] == 0) {
          // North cell is open
          maze[i - 1][j] = 1;
        }
        if (j < COLS - 1 && maze[i][j + 1] == 0) {
          // East cell is open
          maze[i][j + 1] = 1;
        }
        if (i < ROWS - 1 && maze[i + 1][j] == 0) {
          // South cell is open
          maze[i + 1][j] = 1;
        }
        if (j > 0 && maze[i][j - 1] == 0) {
          // West cell is open
          maze[i][j - 1] = 1;
        }
      }
    }
  }
}

void printMaze() {
  int i, j;

  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      if (maze[i][j] == 1) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the maze
  generateMaze();

  // Print the maze
  printMaze();

  return 0;
}