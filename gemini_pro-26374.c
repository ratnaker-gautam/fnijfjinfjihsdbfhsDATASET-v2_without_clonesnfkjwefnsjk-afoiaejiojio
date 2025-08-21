//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Set the maze dimensions
#define MAZE_WIDTH 50
#define MAZE_HEIGHT 25

// Define the maze cell states
#define CELL_EMPTY 0
#define CELL_WALL 1
#define CELL_VISITED 2

// Create the maze grid
int maze[MAZE_WIDTH][MAZE_HEIGHT];

// Function to generate a random number between two values
int rand_range(int min, int max) {
  return min + rand() % (max - min + 1);
}

// Function to create a new maze
void generate_maze() {
  // Set all cells to walls
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j] = CELL_WALL;
    }
  }

  // Create the maze using a recursive backtracking algorithm
  int x = rand_range(0, MAZE_WIDTH - 1);
  int y = rand_range(0, MAZE_HEIGHT - 1);
  maze[x][y] = CELL_EMPTY;

  while (1) {
    // Find a random direction to move in
    int direction = rand_range(0, 3);

    // Move in the chosen direction
    switch (direction) {
    case 0:
      if (x > 0 && maze[x - 1][y] == CELL_WALL) {
        maze[x - 1][y] = CELL_EMPTY;
        x--;
      }
      break;
    case 1:
      if (y > 0 && maze[x][y - 1] == CELL_WALL) {
        maze[x][y - 1] = CELL_EMPTY;
        y--;
      }
      break;
    case 2:
      if (x < MAZE_WIDTH - 1 && maze[x + 1][y] == CELL_WALL) {
        maze[x + 1][y] = CELL_EMPTY;
        x++;
      }
      break;
    case 3:
      if (y < MAZE_HEIGHT - 1 && maze[x][y + 1] == CELL_WALL) {
        maze[x][y + 1] = CELL_EMPTY;
        y++;
      }
      break;
    }

    // If we're back where we started, the maze is complete
    if (x == 0 && y == 0) {
      break;
    }
  }
}

// Function to print the maze to the console
void print_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      switch (maze[i][j]) {
      case CELL_EMPTY:
        printf(" ");
        break;
      case CELL_WALL:
        printf("#");
        break;
      case CELL_VISITED:
        printf(".");
        break;
      }
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a new maze
  generate_maze();

  // Print the maze to the console
  print_maze();

  return 0;
}