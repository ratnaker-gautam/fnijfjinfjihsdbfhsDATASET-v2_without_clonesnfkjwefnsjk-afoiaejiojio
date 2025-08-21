//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Constants and defines
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10
#define VISITED_CELL '*'
#define PATH_CELL '+'

// Maze data structure
char maze[MAZE_HEIGHT][MAZE_WIDTH];

// Function prototypes
void print_maze();
int find_path(int row, int col);

// Main function
int main() {
  // Initialize the maze
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = '#';
    }
  }

  // Create a path through the maze
  find_path(0, 0);

  // Print the maze
  print_maze();

  return 0;
}

// Function to print the maze
void print_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

// Function to find a path through the maze
int find_path(int row, int col) {
  // Check if we have reached the end of the maze
  if (row == MAZE_HEIGHT - 1 && col == MAZE_WIDTH - 1) {
    maze[row][col] = PATH_CELL;
    return 1;
  }

  // Check if we have already visited this cell
  if (maze[row][col] == VISITED_CELL) {
    return 0;
  }

  // Mark this cell as visited
  maze[row][col] = VISITED_CELL;

  // Try all four directions
  if (find_path(row + 1, col) || find_path(row - 1, col) || find_path(row, col + 1) || find_path(row, col - 1)) {
    maze[row][col] = PATH_CELL;
    return 1;
  }

  // If we can't find a path in any direction, backtrack
  maze[row][col] = '#';
  return 0;
}