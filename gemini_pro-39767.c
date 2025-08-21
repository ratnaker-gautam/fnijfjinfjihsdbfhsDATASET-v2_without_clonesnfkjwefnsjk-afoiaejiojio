//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Dimensions of the maze
#define WIDTH 25
#define HEIGHT 25

// Cell types
#define WALL '#'
#define EMPTY ' '
#define START 'S'
#define END 'E'

// Directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Maze data structure
char maze[HEIGHT][WIDTH];

// Stack for backtracking
int stack[WIDTH * HEIGHT];
int stack_top = -1;

// Function to push a cell onto the stack
void push(int x, int y) {
  stack[++stack_top] = x * WIDTH + y;
}

// Function to pop a cell from the stack
void pop(int *x, int *y) {
  int index = stack[stack_top--];
  *x = index / WIDTH;
  *y = index % WIDTH;
}

// Function to generate a random number between 0 and 3
int random_direction() {
  return rand() % 4;
}

// Function to generate a maze
void generate_maze() {
  // Initialize the maze with walls
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = WALL;
    }
  }

  // Create a stack of the starting cell
  push(0, 0);

  // While the stack is not empty
  while (stack_top != -1) {
    // Pop a cell from the stack
    int x, y;
    pop(&x, &y);

    // Mark the cell as empty
    maze[x][y] = EMPTY;

    // Get a random direction
    int direction = random_direction();

    // While the cell in the chosen direction is a wall
    while (maze[x + direction == NORTH ? x - 1 : x + 1][y + direction == EAST ? y + 1 : y - 1] == WALL) {
      // Get a new random direction
      direction = random_direction();
    }

    // Carve a path in the chosen direction
    maze[x + direction == NORTH ? x - 1 : x + 1][y + direction == EAST ? y + 1 : y - 1] = EMPTY;

    // Push the new cell onto the stack
    push(x + direction == NORTH ? x - 1 : x + 1, y + direction == EAST ? y + 1 : y - 1);
  }

  // Set the starting and ending cells
  maze[0][0] = START;
  maze[HEIGHT - 1][WIDTH - 1] = END;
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
  // Initialize the random seed
  srand(time(NULL));

  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  return 0;
}