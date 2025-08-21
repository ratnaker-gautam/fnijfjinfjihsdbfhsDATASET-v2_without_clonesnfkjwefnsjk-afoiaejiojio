//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: inquisitive
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define WIDTH 20
#define HEIGHT 10

int maze[HEIGHT][WIDTH];

void generateMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 1; // Initialize all cells to walls
    }
  }

  // Create the starting point
  maze[0][0] = 0; // Mark the starting point as open

  // Create the ending point
  maze[HEIGHT - 1][WIDTH - 1] = 0; // Mark the ending point as open

  // Generate the maze
  for (int i = 1; i < HEIGHT - 1; i++) {
    for (int j = 1; j < WIDTH - 1; j++) {
      if (maze[i][j] == 1) { // If the cell is a wall
        // Choose a random direction to open the wall
        int direction = rand() % 4; // 0: up, 1: right, 2: down, 3: left

        switch (direction) {
          case 0: // Up
            if (maze[i - 1][j] == 0) { // If the cell above is open
              maze[i][j] = 0; // Open the wall
              maze[i - 1][j] = 0; // Open the cell above
            }
            break;
          case 1: // Right
            if (maze[i][j + 1] == 0) { // If the cell to the right is open
              maze[i][j] = 0; // Open the wall
              maze[i][j + 1] = 0; // Open the cell to the right
            }
            break;
          case 2: // Down
            if (maze[i + 1][j] == 0) { // If the cell below is open
              maze[i][j] = 0; // Open the wall
              maze[i + 1][j] = 0; // Open the cell below
            }
            break;
          case 3: // Left
            if (maze[i][j - 1] == 0) { // If the cell to the left is open
              maze[i][j] = 0; // Open the wall
              maze[i][j - 1] = 0; // Open the cell to the left
            }
            break;
        }
      }
    }
  }
}

void printMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (maze[i][j] == 1) { // If the cell is a wall
        printf("#"); // Print a wall character
      } else { // If the cell is open
        printf(" "); // Print a space character
      }
    }
    printf("\n"); // Print a newline character
  }
}

int main() {
  srand(time(NULL)); // Seed the random number generator

  generateMaze(); // Generate the maze

  printMaze(); // Print the maze

  return 0;
}