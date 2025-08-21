//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Defines the size of the maze
#define MAZE_SIZE 10

// Defines the possible directions to move in the maze
enum direction {
  NORTH,
  EAST,
  SOUTH,
  WEST
};

// Defines the possible states of a cell in the maze
enum cell_state {
  UNVISITED,
  VISITED,
  WALL
};

// Defines a cell in the maze
struct cell {
  enum cell_state state;
  enum direction came_from;
};

// Defines the maze
struct maze {
  struct cell cells[MAZE_SIZE][MAZE_SIZE];
};

// Initializes the maze
void initialize_maze(struct maze *maze) {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze->cells[i][j].state = UNVISITED;
      maze->cells[i][j].came_from = -1;
    }
  }
}

// Prints the maze to the console
void print_maze(struct maze *maze) {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      switch (maze->cells[i][j].state) {
        case UNVISITED:
          printf("  ");
          break;
        case VISITED:
          printf("##");
          break;
        case WALL:
          printf("  ");
          break;
      }
    }
    printf("\n");
  }
}

// Recursive function to generate the maze using depth-first search
void generate_maze(struct maze *maze, int row, int col) {
  // Mark the current cell as visited
  maze->cells[row][col].state = VISITED;

  // Get a list of unvisited neighbors
  int neighbors[4];
  int num_neighbors = 0;
  if (row > 0 && maze->cells[row - 1][col].state == UNVISITED) {
    neighbors[num_neighbors++] = NORTH;
  }
  if (col < MAZE_SIZE - 1 && maze->cells[row][col + 1].state == UNVISITED) {
    neighbors[num_neighbors++] = EAST;
  }
  if (row < MAZE_SIZE - 1 && maze->cells[row + 1][col].state == UNVISITED) {
    neighbors[num_neighbors++] = SOUTH;
  }
  if (col > 0 && maze->cells[row][col - 1].state == UNVISITED) {
    neighbors[num_neighbors++] = WEST;
  }

  // If there are no unvisited neighbors, return
  if (num_neighbors == 0) {
    return;
  }

  // Choose a random neighbor
  int random_neighbor = rand() % num_neighbors;

  // Recursively generate the maze in the chosen direction
  switch (neighbors[random_neighbor]) {
    case NORTH:
      generate_maze(maze, row - 1, col);
      maze->cells[row][col].came_from = NORTH;
      break;
    case EAST:
      generate_maze(maze, row, col + 1);
      maze->cells[row][col].came_from = EAST;
      break;
    case SOUTH:
      generate_maze(maze, row + 1, col);
      maze->cells[row][col].came_from = SOUTH;
      break;
    case WEST:
      generate_maze(maze, row, col - 1);
      maze->cells[row][col].came_from = WEST;
      break;
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a new maze
  struct maze maze;
  initialize_maze(&maze);

  // Generate the maze
  generate_maze(&maze, 0, 0);

  // Print the maze to the console
  print_maze(&maze);

  return 0;
}