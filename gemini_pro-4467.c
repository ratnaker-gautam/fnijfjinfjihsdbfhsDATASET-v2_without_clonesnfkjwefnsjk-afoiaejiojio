//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

// The grid of cells
int grid[MAX_WIDTH][MAX_HEIGHT];

// The stack of cells to visit
int stack[MAX_WIDTH * MAX_HEIGHT];
int stack_top = 0;

// The current position of the explorer
int x = 0;
int y = 0;

// The direction the explorer is facing
int direction = 0; // 0 = north, 1 = east, 2 = south, 3 = west

// Function to push a cell onto the stack
void push(int x, int y) {
  stack[stack_top++] = x;
  stack[stack_top++] = y;
}

// Function to pop a cell from the stack
void pop(int *x, int *y) {
  *x = stack[--stack_top];
  *y = stack[--stack_top];
}

// Function to generate a maze
void generate_maze() {
  // Initialize the grid
  for (int i = 0; i < MAX_WIDTH; i++) {
    for (int j = 0; j < MAX_HEIGHT; j++) {
      grid[i][j] = 1; // 1 = wall
    }
  }

  // Set the starting cell
  grid[x][y] = 0; // 0 = open

  // While there are still cells to visit
  while (stack_top > 0) {
    // Get the current cell
    pop(&x, &y);

    // Choose a random direction
    direction = rand() % 4;

    // If the cell to the north is open, move north
    if (direction == 0 && grid[x][y - 1] == 0) {
      grid[x][y - 1] = 1;
      push(x, y - 1);
    }
    // If the cell to the east is open, move east
    else if (direction == 1 && grid[x + 1][y] == 0) {
      grid[x + 1][y] = 1;
      push(x + 1, y);
    }
    // If the cell to the south is open, move south
    else if (direction == 2 && grid[x][y + 1] == 0) {
      grid[x][y + 1] = 1;
      push(x, y + 1);
    }
    // If the cell to the west is open, move west
    else if (direction == 3 && grid[x - 1][y] == 0) {
      grid[x - 1][y] = 1;
      push(x - 1, y);
    }
  }
}

// Function to print the maze
void print_maze() {
  for (int i = 0; i < MAX_WIDTH; i++) {
    for (int j = 0; j < MAX_HEIGHT; j++) {
      if (grid[i][j] == 1) {
        printf("#"); // Wall
      } else {
        printf(" "); // Open space
      }
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  return 0;
}