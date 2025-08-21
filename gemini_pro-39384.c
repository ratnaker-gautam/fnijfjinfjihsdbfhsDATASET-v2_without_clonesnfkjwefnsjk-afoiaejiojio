//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Dimensions of the maze
#define ROWS 10
#define COLS 10

// Directions
enum direction {
  NORTH,
  EAST,
  SOUTH,
  WEST
};

// Cell types
enum cell {
  EMPTY,
  WALL
};

// Maze structure
struct maze {
  enum cell cells[ROWS][COLS];
};

// Function to create a new maze
struct maze* create_maze() {
  struct maze* maze = malloc(sizeof(struct maze));
  if (maze == NULL) {
    return NULL;
  }

  // Initialize all cells to WALL
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      maze->cells[i][j] = WALL;
    }
  }

  // Set the starting cell to EMPTY
  maze->cells[0][0] = EMPTY;

  // Create the maze recursively
  create_maze_recursive(maze, 0, 0);

  return maze;
}

// Function to create a maze recursively
void create_maze_recursive(struct maze* maze, int row, int col) {
  // Mark the current cell as visited
  maze->cells[row][col] = EMPTY;

  // Get a list of all possible directions
  enum direction directions[4] = {NORTH, EAST, SOUTH, WEST};

  // Shuffle the list of directions
  for (int i = 0; i < 4; i++) {
    int j = rand() % 4;
    enum direction temp = directions[i];
    directions[i] = directions[j];
    directions[j] = temp;
  }

  // Try each direction in the shuffled order
  for (int i = 0; i < 4; i++) {
    enum direction direction = directions[i];

    // Get the next cell in the given direction
    int next_row = row;
    int next_col = col;
    switch (direction) {
      case NORTH:
        next_row--;
        break;
      case EAST:
        next_col++;
        break;
      case SOUTH:
        next_row++;
        break;
      case WEST:
        next_col--;
        break;
    }

    // If the next cell is within the bounds of the maze and is a WALL,
    // then create a passage to the next cell and call the function recursively
    if (next_row >= 0 && next_row < ROWS && next_col >= 0 && next_col < COLS && maze->cells[next_row][next_col] == WALL) {
      switch (direction) {
        case NORTH:
          maze->cells[row][col] |= 0x01;
          maze->cells[next_row][next_col] |= 0x08;
          break;
        case EAST:
          maze->cells[row][col] |= 0x02;
          maze->cells[next_row][next_col] |= 0x04;
          break;
        case SOUTH:
          maze->cells[row][col] |= 0x08;
          maze->cells[next_row][next_col] |= 0x01;
          break;
        case WEST:
          maze->cells[row][col] |= 0x04;
          maze->cells[next_row][next_col] |= 0x02;
          break;
      }

      create_maze_recursive(maze, next_row, next_col);
    }
  }
}

// Function to print the maze
void print_maze(struct maze* maze) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      switch (maze->cells[i][j]) {
        case EMPTY:
          printf("  ");
          break;
        case WALL:
          printf("##");
          break;
      }
    }
    printf("\n");
  }
}

// Function to destroy the maze
void destroy_maze(struct maze* maze) {
  free(maze);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a new maze
  struct maze* maze = create_maze();

  // Print the maze
  print_maze(maze);

  // Destroy the maze
  destroy_maze(maze);

  return 0;
}