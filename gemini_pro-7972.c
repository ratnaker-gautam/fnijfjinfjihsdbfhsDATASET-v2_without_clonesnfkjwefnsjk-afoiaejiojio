//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the maze
#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

// Define the possible directions
typedef enum {
  NORTH,
  SOUTH,
  EAST,
  WEST
} direction;

// Create a struct to represent a cell in the maze
typedef struct cell {
  int north;  // 0 means the north wall is open, 1 means it is closed
  int south;  // 0 means the south wall is open, 1 means it is closed
  int east;   // 0 means the east wall is open, 1 means it is closed
  int west;   // 0 means the west wall is open, 1 means it is closed
} cell;

// Create a struct to represent the maze
typedef struct maze {
  cell grid[MAZE_WIDTH][MAZE_HEIGHT];
} maze;

// Create a function to initialize the maze
void init_maze(maze *m) {
  // Set all cells to be closed
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      m->grid[i][j].north = 1;
      m->grid[i][j].south = 1;
      m->grid[i][j].east = 1;
      m->grid[i][j].west = 1;
    }
  }
}

// Create a function to generate a maze using the depth-first search algorithm
void generate_maze(maze *m) {
  // Initialize the stack
  int stack[MAZE_WIDTH * MAZE_HEIGHT];
  int top = 0;

  // Push the starting cell onto the stack
  stack[top++] = 0;

  // While the stack is not empty
  while (top > 0) {
    // Pop the top cell off the stack
    int cell = stack[--top];

    // Get the row and column of the cell
    int row = cell / MAZE_WIDTH;
    int column = cell % MAZE_WIDTH;

    // Open the north wall if possible
    if (row > 0 && m->grid[row][column].north == 1) {
      m->grid[row][column].north = 0;
      m->grid[row - 1][column].south = 0;
      stack[top++] = cell - MAZE_WIDTH;
    }

    // Open the south wall if possible
    if (row < MAZE_HEIGHT - 1 && m->grid[row][column].south == 1) {
      m->grid[row][column].south = 0;
      m->grid[row + 1][column].north = 0;
      stack[top++] = cell + MAZE_WIDTH;
    }

    // Open the east wall if possible
    if (column < MAZE_WIDTH - 1 && m->grid[row][column].east == 1) {
      m->grid[row][column].east = 0;
      m->grid[row][column + 1].west = 0;
      stack[top++] = cell + 1;
    }

    // Open the west wall if possible
    if (column > 0 && m->grid[row][column].west == 1) {
      m->grid[row][column].west = 0;
      m->grid[row][column - 1].east = 0;
      stack[top++] = cell - 1;
    }
  }
}

// Create a function to print the maze
void print_maze(maze *m) {
  // Print the top border
  printf("+");
  for (int i = 0; i < MAZE_WIDTH * 2; i++) {
    printf("-");
  }
  printf("+");
  printf("\n");

  // Print the grid
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    printf("|");
    for (int j = 0; j < MAZE_WIDTH; j++) {
      // Print the north wall
      if (m->grid[i][j].north == 1) {
        printf(" ");
      } else {
        printf(" ");
      }
      // Print the east wall
      if (m->grid[i][j].east == 1) {
        printf(" |");
      } else {
        printf("  ");
      }
    }
    printf("\n");
    // Print the south wall
    printf("|");
    for (int j = 0; j < MAZE_WIDTH; j++) {
      if (m->grid[i][j].south == 1) {
        printf(" ");
      } else {
        printf(" ");
      }
      // Print the west wall
      if (m->grid[i][j].west == 1) {
        printf("_|");
      } else {
        printf(" |");
      }
    }
    printf("\n");
  }

  // Print the bottom border
  printf("+");
  for (int i = 0; i < MAZE_WIDTH * 2; i++) {
    printf("-");
  }
  printf("+");
  printf("\n");
}

// Create a function to solve the maze using the depth-first search algorithm
int solve_maze(maze *m, int start_row, int start_column, int end_row, int end_column) {
  // Initialize the stack
  int stack[MAZE_WIDTH * MAZE_HEIGHT];
  int top = 0;

  // Push the starting cell onto the stack
  stack[top++] = start_row * MAZE_WIDTH + start_column;

  // While the stack is not empty
  while (top > 0) {
    // Pop the top cell off the stack
    int cell = stack[--top];

    // Get the row and column of the cell
    int row = cell / MAZE_WIDTH;
    int column = cell % MAZE_WIDTH;

    // If the cell is the end cell, we have found a solution
    if (row == end_row && column == end_column) {
      return 1;
    }

    // Push the north cell onto the stack if possible
    if (row > 0 && m->grid[row][column].north == 0) {
      stack[top++] = cell - MAZE_WIDTH;
    }

    // Push the south cell onto the stack if possible
    if (row < MAZE_HEIGHT - 1 && m->grid[row][column].south == 0) {
      stack[top++] = cell + MAZE_WIDTH;
    }

    // Push the east cell onto the stack if possible
    if (column < MAZE_WIDTH - 1 && m->grid[row][column].east == 0) {
      stack[top++] = cell + 1;
    }

    // Push the west cell onto the stack if possible
    if (column > 0 && m->grid[row][column].west == 0) {
      stack[top++] = cell - 1;
    }
  }

  // If the stack is empty, we have not found a solution
  return 0;
}

// Create a function to main
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a maze
  maze m;

  // Initialize the maze
  init_maze(&m);

  // Generate the maze
  generate_maze(&m);

  // Print the maze
  print_maze(&m);

  // Solve the maze
  int start_row = 0;
  int start_column = 0;
  int end_row = MAZE_HEIGHT - 1;
  int end_column = MAZE_WIDTH - 1;
  int solution = solve_maze(&m, start_row, start_column, end_row, end_column);

  // Print whether the maze was solved
  if (solution) {
    printf("The maze was solved!\n");
  } else {
    printf("The maze was not solved.\n");
  }

  return 0;
}