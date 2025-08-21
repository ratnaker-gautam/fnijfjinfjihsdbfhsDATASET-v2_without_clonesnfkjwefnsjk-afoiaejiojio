//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the possible directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Define the maze data structure
typedef struct {
  int data;
  int visited;
} cell_t;

// Define the maze type
typedef struct {
  cell_t cells[MAZE_WIDTH][MAZE_HEIGHT];
} maze_t;

// Create a new maze
maze_t* create_maze() {
  maze_t* maze = malloc(sizeof(maze_t));
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze->cells[i][j].data = 0;
      maze->cells[i][j].visited = 0;
    }
  }
  return maze;
}

// Free the maze
void free_maze(maze_t* maze) {
  free(maze);
}

// Print the maze
void print_maze(maze_t* maze) {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      printf("%d ", maze->cells[i][j].data);
    }
    printf("\n");
  }
}

// Generate a random maze
void generate_maze(maze_t* maze) {
  // Seed the random number generator
  srand(time(NULL));

  // Create a stack to store the cells that have been visited
  int stack[MAZE_WIDTH * MAZE_HEIGHT];
  int stack_top = 0;

  // Start at a random cell
  int x = rand() % MAZE_WIDTH;
  int y = rand() % MAZE_HEIGHT;

  // Push the starting cell onto the stack
  stack[stack_top++] = x + (y * MAZE_WIDTH);

  // While there are still cells on the stack
  while (stack_top > 0) {
    // Pop the top cell from the stack
    int cell = stack[--stack_top];
    x = cell % MAZE_WIDTH;
    y = cell / MAZE_WIDTH;

    // Mark the cell as visited
    maze->cells[x][y].visited = 1;

    // Get the neighbors of the cell
    int neighbors[4];
    get_neighbors(maze, x, y, neighbors);

    // Shuffle the neighbors
    shuffle(neighbors, 4);

    // For each neighbor
    for (int i = 0; i < 4; i++) {
      // If the neighbor is not visited
      if (!maze->cells[neighbors[i] % MAZE_WIDTH][neighbors[i] / MAZE_WIDTH].visited) {
        // Push the neighbor onto the stack
        stack[stack_top++] = neighbors[i];

        // Break the loop
        break;
      }
    }
  }
}

// Get the neighbors of a cell
void get_neighbors(maze_t* maze, int x, int y, int* neighbors) {
  neighbors[0] = x + (y - 1) * MAZE_WIDTH; // North
  neighbors[1] = x + 1 + y * MAZE_WIDTH; // East
  neighbors[2] = x + (y + 1) * MAZE_WIDTH; // South
  neighbors[3] = x - 1 + y * MAZE_WIDTH; // West
}

// Shuffle an array
void shuffle(int* array, int size) {
  for (int i = 0; i < size; i++) {
    int j = rand() % size;
    int temp = array[i];
    array[i] = array[j];
    array[j] = temp;
  }
}

// Find a route through the maze
int find_route(maze_t* maze, int start_x, int start_y, int end_x, int end_y) {
  // Create a stack to store the cells that have been visited
  int stack[MAZE_WIDTH * MAZE_HEIGHT];
  int stack_top = 0;

  // Start at the starting cell
  int x = start_x;
  int y = start_y;

  // Push the starting cell onto the stack
  stack[stack_top++] = x + (y * MAZE_WIDTH);

  // While there are still cells on the stack
  while (stack_top > 0) {
    // Pop the top cell from the stack
    int cell = stack[--stack_top];
    x = cell % MAZE_WIDTH;
    y = cell / MAZE_WIDTH;

    // Check if the cell is the end cell
    if (x == end_x && y == end_y) {
      return 1;
    }

    // Get the neighbors of the cell
    int neighbors[4];
    get_neighbors(maze, x, y, neighbors);

    // For each neighbor
    for (int i = 0; i < 4; i++) {
      // If the neighbor is not visited
      if (!maze->cells[neighbors[i] % MAZE_WIDTH][neighbors[i] / MAZE_WIDTH].visited) {
        // Push the neighbor onto the stack
        stack[stack_top++] = neighbors[i];
      }
    }
  }

  // No route found
  return 0;
}

// Main function
int main() {
  // Create a new maze
  maze_t* maze = create_maze();

  // Generate the maze
  generate_maze(maze);

  // Print the maze
  print_maze(maze);

  // Find a route through the maze
  int route_found = find_route(maze, 0, 0, MAZE_WIDTH - 1, MAZE_HEIGHT - 1);

  // Print the route
  if (route_found) {
    printf("Route found!\n");
  } else {
    printf("No route found.\n");
  }

  // Free the maze
  free_maze(maze);

  return 0;
}