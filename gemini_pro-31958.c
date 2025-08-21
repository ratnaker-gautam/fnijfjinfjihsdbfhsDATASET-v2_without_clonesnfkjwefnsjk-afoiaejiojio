//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// The maze grid
char grid[HEIGHT][WIDTH];

// The stack of visited cells
int stack[WIDTH * HEIGHT];
int top = 0;

// The current cell
int x = 0;
int y = 0;

// The directions
int dx[] = {0, 1, 0, -1};
int dy[] = {-1, 0, 1, 0};

// Initialize the grid
void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = '#';
    }
  }
}

// Push a cell onto the stack
void push(int x, int y) {
  stack[top++] = x * WIDTH + y;
}

// Pop a cell from the stack
void pop() {
  top--;
}

// Is the cell valid?
int is_valid(int x, int y) {
  return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] == '#';
}

// Generate the maze
void generate_maze() {
  // Initialize the grid
  init_grid();

  // Push the starting cell onto the stack
  push(x, y);

  // While the stack is not empty
  while (top > 0) {
    // Pop a cell from the stack
    pop();

    // Mark the cell as visited
    grid[y][x] = ' ';

    // Shuffle the directions
    int shuffled_dx[4];
    int shuffled_dy[4];
    for (int i = 0; i < 4; i++) {
      shuffled_dx[i] = dx[i];
      shuffled_dy[i] = dy[i];
    }
    for (int i = 0; i < 4; i++) {
      int j = rand() % 4;
      int tmp_dx = shuffled_dx[i];
      int tmp_dy = shuffled_dy[i];
      shuffled_dx[i] = shuffled_dx[j];
      shuffled_dy[i] = shuffled_dy[j];
      shuffled_dx[j] = tmp_dx;
      shuffled_dy[j] = tmp_dy;
    }

    // For each direction
    for (int i = 0; i < 4; i++) {
      // Get the next cell in the direction
      int next_x = x + shuffled_dx[i];
      int next_y = y + shuffled_dy[i];

      // If the cell is valid and unvisited
      if (is_valid(next_x, next_y)) {
        // Push the next cell onto the stack
        push(next_x, next_y);

        // Move to the next cell
        x = next_x;
        y = next_y;

        // Break out of the loop
        break;
      }
    }
  }
}

// Print the maze
void print_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j]);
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