//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 25

// Initialize the maze
char maze[HEIGHT][WIDTH];

// Function to generate a maze
void generate_maze() {
  // Set all cells to walls
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = '#';
    }
  }

  // Create a stack to keep track of visited cells
  int stack[WIDTH * HEIGHT];
  int top = -1;

  // Pick a random starting cell
  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;

  // Push the starting cell onto the stack
  stack[++top] = x + y * WIDTH;

  // While the stack is not empty
  while (top >= 0) {
    // Pop the top cell from the stack
    int cell = stack[top--];
    int x = cell % WIDTH;
    int y = cell / WIDTH;

    // Mark the cell as visited
    maze[y][x] = '.';

    // Get the neighbors of the cell
    int neighbors[4];
    neighbors[0] = (x + 1 < WIDTH) ? cell + 1 : -1;
    neighbors[1] = (y + 1 < HEIGHT) ? cell + WIDTH : -1;
    neighbors[2] = (x - 1 >= 0) ? cell - 1 : -1;
    neighbors[3] = (y - 1 >= 0) ? cell - WIDTH : -1;

    // Shuffle the neighbors
    for (int i = 0; i < 4; i++) {
      int j = rand() % 4;
      int temp = neighbors[i];
      neighbors[i] = neighbors[j];
      neighbors[j] = temp;
    }

    // Push the unvisited neighbors onto the stack
    for (int i = 0; i < 4; i++) {
      if (neighbors[i] != -1 && maze[neighbors[i] / WIDTH][neighbors[i] % WIDTH] == '#') {
        stack[++top] = neighbors[i];
      }
    }
  }
}

// Function to print the maze
void print_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Set the random seed
  srand(time(NULL));

  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  return 0;
}