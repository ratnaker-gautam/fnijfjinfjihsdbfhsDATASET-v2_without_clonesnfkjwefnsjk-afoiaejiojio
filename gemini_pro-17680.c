//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The maze dimensions
#define WIDTH  61
#define HEIGHT 41

// The maze grid
int grid[HEIGHT][WIDTH];

// The directions
enum direction {
  NORTH,
  EAST,
  SOUTH,
  WEST
};

// The stack of cells to be visited
struct stack {
  int top;
  int cells[HEIGHT * WIDTH];
};

// Initialize the maze grid
void init_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = 1;
    }
  }
}

// Push a cell onto the stack
void push(struct stack *stack, int cell) {
  stack->cells[++stack->top] = cell;
}

// Pop a cell from the stack
int pop(struct stack *stack) {
  return stack->cells[stack->top--];
}

// Check if a cell is valid
int is_valid(int cell) {
  return cell >= 0 && cell < HEIGHT * WIDTH && grid[cell / WIDTH][cell % WIDTH] == 1;
}

// Get a random direction
enum direction get_random_direction() {
  return rand() % 4;
}

// Generate the maze
void generate_maze() {
  // Initialize the stack
  struct stack stack;
  stack.top = -1;

  // Choose a starting cell
  int cell = rand() % (HEIGHT * WIDTH);

  // Mark the starting cell as visited
  grid[cell / WIDTH][cell % WIDTH] = 0;

  // Push the starting cell onto the stack
  push(&stack, cell);

  // While the stack is not empty
  while (stack.top != -1) {
    // Pop a cell from the stack
    cell = pop(&stack);

    // Get the neighbors of the cell
    int neighbors[4];
    neighbors[NORTH] = cell - WIDTH;
    neighbors[EAST]  = cell + 1;
    neighbors[SOUTH] = cell + WIDTH;
    neighbors[WEST]  = cell - 1;

    // Shuffle the neighbors
    for (int i = 0; i < 4; i++) {
      int j = rand() % 4;
      int temp = neighbors[i];
      neighbors[i] = neighbors[j];
      neighbors[j] = temp;
    }

    // Try each neighbor
    for (int i = 0; i < 4; i++) {
      // If the neighbor is valid
      if (is_valid(neighbors[i])) {
        // Mark the neighbor as visited
        grid[neighbors[i] / WIDTH][neighbors[i] % WIDTH] = 0;

        // Push the neighbor onto the stack
        push(&stack, neighbors[i]);
      }
    }
  }
}

// Print the maze
void print_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (grid[i][j] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the maze
  init_maze();

  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  return 0;
}