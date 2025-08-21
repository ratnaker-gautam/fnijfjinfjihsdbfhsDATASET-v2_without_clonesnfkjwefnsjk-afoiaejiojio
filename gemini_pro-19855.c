//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: safe
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the maze dimensions
#define WIDTH 20
#define HEIGHT 20

// Define the different types of cells in the maze
typedef enum {
  WALL,
  SPACE,
  START,
  END
} CellType;

// Define the structure of a cell in the maze
typedef struct {
  CellType type;
  bool visited;
} Cell;

// Create a new maze
Cell maze[HEIGHT][WIDTH];

// Initialize the maze with all walls
void init_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j].type = WALL;
      maze[i][j].visited = false;
    }
  }
}

// Generate a maze using the recursive backtracking algorithm
void generate_maze() {
  // Set the starting and ending points of the maze
  maze[0][0].type = START;
  maze[HEIGHT - 1][WIDTH - 1].type = END;

  // Create a stack to store the cells that have been visited
  int stack[HEIGHT * WIDTH];
  int stack_size = 0;

  // Start at the starting point of the maze
  int current_x = 0;
  int current_y = 0;

  // While the stack is not empty or the current cell has not been visited
  while (stack_size > 0 || !maze[current_y][current_x].visited) {
    // Mark the current cell as visited
    maze[current_y][current_x].visited = true;

    // Get the list of unvisited neighbors of the current cell
    int neighbors[4];
    int num_neighbors = 0;
    if (current_x > 0 && !maze[current_y][current_x - 1].visited) {
      neighbors[num_neighbors++] = -1;
    }
    if (current_y > 0 && !maze[current_y - 1][current_x].visited) {
      neighbors[num_neighbors++] = -WIDTH;
    }
    if (current_x < WIDTH - 1 && !maze[current_y][current_x + 1].visited) {
      neighbors[num_neighbors++] = 1;
    }
    if (current_y < HEIGHT - 1 && !maze[current_y + 1][current_x].visited) {
      neighbors[num_neighbors++] = WIDTH;
    }

    // If there are unvisited neighbors, choose one randomly
    if (num_neighbors > 0) {
      int neighbor_index = rand() % num_neighbors;
      int neighbor_x = current_x + neighbors[neighbor_index] % WIDTH;
      int neighbor_y = current_y + neighbors[neighbor_index] / WIDTH;

      // Carve a path to the unvisited neighbor
      maze[current_y][current_x].type = SPACE;
      maze[neighbor_y][neighbor_x].type = SPACE;

      // Push the current cell onto the stack
      stack[stack_size++] = current_y * WIDTH + current_x;

      // Move to the next cell
      current_x = neighbor_x;
      current_y = neighbor_y;
    } else {
      // If there are no unvisited neighbors, pop the current cell from the stack
      stack_size--;
      current_y = stack[stack_size] / WIDTH;
      current_x = stack[stack_size] % WIDTH;
    }
  }
}

// Print the maze to the console
void print_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      switch (maze[i][j].type) {
        case WALL:
          printf("#");
          break;
        case SPACE:
          printf(".");
          break;
        case START:
          printf("S");
          break;
        case END:
          printf("E");
          break;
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

  // Print the maze to the console
  print_maze();

  return 0;
}