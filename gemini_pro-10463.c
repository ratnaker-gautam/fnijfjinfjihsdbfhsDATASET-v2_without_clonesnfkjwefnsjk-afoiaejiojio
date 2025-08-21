//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the maze
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the possible directions of movement
enum direction {
  NORTH,
  EAST,
  SOUTH,
  WEST
};

// Create a struct to represent a cell in the maze
typedef struct cell {
  int visited;
  int walls[4]; // 0 = no wall, 1 = wall
} cell;

// Create the maze
cell maze[MAZE_WIDTH][MAZE_HEIGHT];

// Function to generate the maze using a depth-first search algorithm
void generate_maze() {
  // Initialize the maze
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j].visited = 0;
      for (int k = 0; k < 4; k++) {
        maze[i][j].walls[k] = 1;
      }
    }
  }

  // Set the starting position
  int x = 0;
  int y = 0;

  // Create a stack to store the cells that have been visited
  int stack[MAZE_WIDTH * MAZE_HEIGHT];
  int stack_size = 0;

  // While the stack is not empty
  while (stack_size > 0) {
    // Pop the top cell from the stack
    x = stack[--stack_size];
    y = stack[--stack_size];

    // Mark the current cell as visited
    maze[x][y].visited = 1;

    // Get a list of the unvisited neighbors of the current cell
    int neighbors[4];
    int num_neighbors = 0;
    if (x > 0 && !maze[x - 1][y].visited) {
      neighbors[num_neighbors++] = NORTH;
    }
    if (y < MAZE_HEIGHT - 1 && !maze[x][y + 1].visited) {
      neighbors[num_neighbors++] = EAST;
    }
    if (x < MAZE_WIDTH - 1 && !maze[x + 1][y].visited) {
      neighbors[num_neighbors++] = SOUTH;
    }
    if (y > 0 && !maze[x][y - 1].visited) {
      neighbors[num_neighbors++] = WEST;
    }

    // If the current cell has unvisited neighbors
    if (num_neighbors > 0) {
      // Choose a random unvisited neighbor
      int neighbor = neighbors[rand() % num_neighbors];

      // Knock down the wall between the current cell and the chosen neighbor
      switch (neighbor) {
        case NORTH:
          maze[x][y].walls[NORTH] = 0;
          maze[x - 1][y].walls[SOUTH] = 0;
          break;
        case EAST:
          maze[x][y].walls[EAST] = 0;
          maze[x][y + 1].walls[WEST] = 0;
          break;
        case SOUTH:
          maze[x][y].walls[SOUTH] = 0;
          maze[x + 1][y].walls[NORTH] = 0;
          break;
        case WEST:
          maze[x][y].walls[WEST] = 0;
          maze[x][y - 1].walls[EAST] = 0;
          break;
      }

      // Push the chosen neighbor onto the stack
      stack[stack_size++] = x;
      stack[stack_size++] = y;
    }
  }
}

// Function to print the maze
void print_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      printf("+");
      if (maze[i][j].walls[NORTH]) {
        printf("---");
      } else {
        printf("   ");
      }
    }
    printf("+\n");
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      if (maze[i][j].walls[WEST]) {
        printf("|   ");
      } else {
        printf("    ");
      }
    }
    printf("|\n");
  }
  for (int j = 0; j < MAZE_HEIGHT; j++) {
    printf("+---");
  }
  printf("+\n");
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  return 0;
}