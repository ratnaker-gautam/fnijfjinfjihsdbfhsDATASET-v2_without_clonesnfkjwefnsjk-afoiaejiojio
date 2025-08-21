//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the grid
#define GRID_SIZE 10
int grid[GRID_SIZE][GRID_SIZE];

// Define the start and end points
int start_x, start_y;
int end_x, end_y;

// Define the path
int path[GRID_SIZE][GRID_SIZE];

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to find the path
int find_path() {
  // Initialize the path
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      path[i][j] = 0;
    }
  }

  // Set the start and end points
  path[start_x][start_y] = 1;
  path[end_x][end_y] = 2;

  // Loop until the path is found
  while (path[end_x][end_y] != 2) {
    // Iterate over the grid
    for (int i = 0; i < GRID_SIZE; i++) {
      for (int j = 0; j < GRID_SIZE; j++) {
        // If the current cell is not an obstacle
        if (grid[i][j] != 1) {
          // Check if the cell is adjacent to the start point
          if (i == start_x && j == start_y) {
            // Set the cell to the start point
            path[i][j] = 1;
          }
          // Check if the cell is adjacent to the end point
          else if (i == end_x && j == end_y) {
            // Set the cell to the end point
            path[i][j] = 2;
          }
          // Check if the cell is adjacent to another cell in the path
          else if (path[i - 1][j] == 1 || path[i + 1][j] == 1 || path[i][j - 1] == 1 || path[i][j + 1] == 1) {
            // Set the cell to the path
            path[i][j] = 1;
          }
        }
      }
    }

    // Print the path
    print_grid();
  }

  return 0;
}

// Main function
int main() {
  // Initialize the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }

  // Set the start and end points
  start_x = 0;
  start_y = 0;
  end_x = GRID_SIZE - 1;
  end_y = GRID_SIZE - 1;

  // Find the path
  find_path();

  return 0;
}