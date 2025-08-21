//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Directions
const int directions[4] = {NORTH, EAST, SOUTH, WEST};

// Grid
int grid[10][10];

// Stack
int stack[100];
int stack_ptr = 0;

// Function to push a value onto the stack
void push(int value) {
  stack[stack_ptr++] = value;
}

// Function to pop a value from the stack
int pop() {
  return stack[--stack_ptr];
}

// Function to generate a random direction
int random_direction() {
  return directions[rand() % 4];
}

// Function to generate a maze
void generate_maze() {
  // Initialize the grid
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      grid[i][j] = 0;
    }
  }

  // Start at the top-left corner
  int current_cell_x = 0;
  int current_cell_y = 0;

  // Push the starting cell onto the stack
  push(current_cell_x);
  push(current_cell_y);

  // While there are still cells to visit
  while (stack_ptr > 0) {
    // Pop the current cell from the stack
    current_cell_x = pop();
    current_cell_y = pop();

    // Mark the current cell as visited
    grid[current_cell_x][current_cell_y] = 1;

    // Get the neighboring cells
    int neighboring_cells[4];
    int neighboring_cells_count = 0;
    if (current_cell_x > 0) {
      neighboring_cells[neighboring_cells_count++] = current_cell_x - 1;
      neighboring_cells[neighboring_cells_count++] = current_cell_y;
    }
    if (current_cell_x < 9) {
      neighboring_cells[neighboring_cells_count++] = current_cell_x + 1;
      neighboring_cells[neighboring_cells_count++] = current_cell_y;
    }
    if (current_cell_y > 0) {
      neighboring_cells[neighboring_cells_count++] = current_cell_x;
      neighboring_cells[neighboring_cells_count++] = current_cell_y - 1;
    }
    if (current_cell_y < 9) {
      neighboring_cells[neighboring_cells_count++] = current_cell_x;
      neighboring_cells[neighboring_cells_count++] = current_cell_y + 1;
    }

    // Shuffle the neighboring cells
    for (int i = 0; i < neighboring_cells_count; i++) {
      int random_index = rand() % neighboring_cells_count;
      int temp = neighboring_cells[i];
      neighboring_cells[i] = neighboring_cells[random_index];
      neighboring_cells[random_index] = temp;
    }

    // Visit the neighboring cells
    for (int i = 0; i < neighboring_cells_count; i++) {
      int neighboring_cell_x = neighboring_cells[i * 2];
      int neighboring_cell_y = neighboring_cells[i * 2 + 1];

      if (grid[neighboring_cell_x][neighboring_cell_y] == 0) {
        // Push the neighboring cell onto the stack
        push(neighboring_cell_x);
        push(neighboring_cell_y);

        // Break the wall between the current cell and the neighboring cell
        switch (current_cell_x - neighboring_cell_x) {
          case 1:
            grid[current_cell_x - 1][current_cell_y] = 1;
            break;
          case -1:
            grid[current_cell_x + 1][current_cell_y] = 1;
            break;
        }
        switch (current_cell_y - neighboring_cell_y) {
          case 1:
            grid[current_cell_x][current_cell_y - 1] = 1;
            break;
          case -1:
            grid[current_cell_x][current_cell_y + 1] = 1;
            break;
        }
      }
    }
  }
}

// Function to print the maze
void print_maze() {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      if (grid[i][j] == 0) {
        printf(" ");
      } else {
        printf("#");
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