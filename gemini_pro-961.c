//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the maze
#define MAZE_SIZE 10

// Define the directions that we can move in
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Define the type of the cell
typedef struct {
  int visited;
  int walls[4]; // 0 = north, 1 = east, 2 = south, 3 = west
} cell;

// Create a new maze
cell maze[MAZE_SIZE][MAZE_SIZE];

// Initialize the maze
void init_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j].visited = 0;
      for (int k = 0; k < 4; k++) {
        maze[i][j].walls[k] = 1;
      }
    }
  }
}

// Print the maze
void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      if (maze[i][j].visited) {
        printf(" ");
      } else {
        printf("#");
      }
      if (maze[i][j].walls[EAST]) {
        printf("|");
      } else {
        printf(" ");
      }
    }
    printf("\n");
    for (int j = 0; j < MAZE_SIZE; j++) {
      if (maze[i][j].walls[SOUTH]) {
        printf("---");
      } else {
        printf("   ");
      }
      if (j < MAZE_SIZE - 1) {
        printf("+");
      }
    }
    printf("\n");
  }
}

// Generate the maze using the depth-first search algorithm
void generate_maze() {
  // Initialize the stack
  int stack[MAZE_SIZE * MAZE_SIZE];
  int top = 0;

  // Push the starting cell onto the stack
  stack[top++] = 0;

  // While the stack is not empty
  while (top > 0) {
    // Pop the current cell from the stack
    int cell = stack[--top];

    // Mark the current cell as visited
    maze[cell / MAZE_SIZE][cell % MAZE_SIZE].visited = 1;

    // Get the neighbors of the current cell
    int neighbors[4];
    int num_neighbors = 0;
    if (cell / MAZE_SIZE > 0 && !maze[(cell / MAZE_SIZE) - 1][cell % MAZE_SIZE].visited) {
      neighbors[num_neighbors++] = cell - MAZE_SIZE;
    }
    if (cell % MAZE_SIZE < MAZE_SIZE - 1 && !maze[cell / MAZE_SIZE][(cell % MAZE_SIZE) + 1].visited) {
      neighbors[num_neighbors++] = cell + 1;
    }
    if (cell / MAZE_SIZE < MAZE_SIZE - 1 && !maze[(cell / MAZE_SIZE) + 1][cell % MAZE_SIZE].visited) {
      neighbors[num_neighbors++] = cell + MAZE_SIZE;
    }
    if (cell % MAZE_SIZE > 0 && !maze[cell / MAZE_SIZE][(cell % MAZE_SIZE) - 1].visited) {
      neighbors[num_neighbors++] = cell - 1;
    }

    // If the current cell has any unvisited neighbors
    if (num_neighbors > 0) {
      // Choose a random unvisited neighbor
      int neighbor = neighbors[rand() % num_neighbors];

      // Remove the wall between the current cell and the neighbor
      int direction;
      if (neighbor == cell - MAZE_SIZE) {
        direction = NORTH;
      } else if (neighbor == cell + 1) {
        direction = EAST;
      } else if (neighbor == cell + MAZE_SIZE) {
        direction = SOUTH;
      } else if (neighbor == cell - 1) {
        direction = WEST;
      }
      maze[cell / MAZE_SIZE][cell % MAZE_SIZE].walls[direction] = 0;
      maze[neighbor / MAZE_SIZE][neighbor % MAZE_SIZE].walls[3 - direction] = 0;

      // Push the neighbor onto the stack
      stack[top++] = neighbor;
    }
  }
}

// Main function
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