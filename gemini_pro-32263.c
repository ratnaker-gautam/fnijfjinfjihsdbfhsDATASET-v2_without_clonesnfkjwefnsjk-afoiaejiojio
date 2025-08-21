//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// A 2D array to represent the maze
int maze[HEIGHT][WIDTH];

// A stack to store the cells that have been visited
int stack[HEIGHT * WIDTH];
int top = 0;

// Function to generate a random number between 0 and n
int rand_int(int n) {
  return rand() % n;
}

// Function to push a cell onto the stack
void push(int x, int y) {
  stack[top++] = x + y * WIDTH;
}

// Function to pop a cell from the stack
int pop() {
  return stack[--top];
}

// Function to check if a cell is valid
int is_valid(int x, int y) {
  return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[y][x] == 0;
}

// Function to generate the maze
void generate_maze() {
  // Initialize the maze
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  // Start at the top-left corner
  int x = 0;
  int y = 0;

  // Push the starting cell onto the stack
  push(x, y);

  // While the stack is not empty
  while (top > 0) {
    // Pop a cell from the stack
    int cell = pop();

    // Get the x and y coordinates of the cell
    x = cell % WIDTH;
    y = cell / WIDTH;

    // Mark the cell as visited
    maze[y][x] = 0;

    // Get a list of valid neighbors
    int neighbors[4];
    int num_neighbors = 0;
    if (is_valid(x + 1, y)) neighbors[num_neighbors++] = x + 1 + y * WIDTH;
    if (is_valid(x - 1, y)) neighbors[num_neighbors++] = x - 1 + y * WIDTH;
    if (is_valid(x, y + 1)) neighbors[num_neighbors++] = x + (y + 1) * WIDTH;
    if (is_valid(x, y - 1)) neighbors[num_neighbors++] = x + (y - 1) * WIDTH;

    // If there are any valid neighbors
    if (num_neighbors > 0) {
      // Choose a random neighbor
      int neighbor = neighbors[rand_int(num_neighbors)];

      // Push the neighbor onto the stack
      push(neighbor % WIDTH, neighbor / WIDTH);
    }
  }
}

// Function to print the maze
void print_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (maze[i][j] == 1) {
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

  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  return 0;
}