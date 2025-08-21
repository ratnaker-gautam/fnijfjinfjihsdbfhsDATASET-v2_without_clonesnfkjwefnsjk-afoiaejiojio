//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maze dimensions
#define WIDTH 20
#define HEIGHT 20

// Define the maze cell types
#define UNVISITED 0
#define VISITED 1
#define WALL 2

// Define the maze directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Define the maze data structure
typedef struct {
  int type; // Cell type (UNVISITED, VISITED, WALL)
  int walls[4]; // Walls in each direction (NORTH, EAST, SOUTH, WEST)
} cell_t;

// Create a new maze
cell_t** create_maze(int width, int height) {
  // Allocate memory for the maze
  cell_t** maze = (cell_t**)malloc(sizeof(cell_t*) * height);
  for (int i = 0; i < height; i++) {
    maze[i] = (cell_t*)malloc(sizeof(cell_t) * width);
  }

  // Initialize the maze cells
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      maze[i][j].type = UNVISITED;
      for (int k = 0; k < 4; k++) {
        maze[i][j].walls[k] = 1;
      }
    }
  }

  // Return the maze
  return maze;
}

// Free the memory allocated for the maze
void free_maze(cell_t** maze, int height) {
  for (int i = 0; i < height; i++) {
    free(maze[i]);
  }
  free(maze);
}

// Print the maze to the console
void print_maze(cell_t** maze, int width, int height) {
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      switch (maze[i][j].type) {
        case UNVISITED:
          printf("  ");
          break;
        case VISITED:
          printf(". ");
          break;
        case WALL:
          printf("# ");
          break;
      }
    }
    printf("\n");
  }
}

// Generate a maze using the recursive backtracking algorithm
cell_t** generate_maze(int width, int height) {
  // Create a new maze
  cell_t** maze = create_maze(width, height);

  // Initialize the random number generator
  srand(time(NULL));

  // Start at the top-left corner of the maze
  int x = 0;
  int y = 0;

  // Recursively generate the maze
  generate_maze_recursive(maze, width, height, &x, &y);

  // Return the maze
  return maze;
}

// Recursively generate the maze
void generate_maze_recursive(cell_t** maze, int width, int height, int *x, int *y) {
  // Mark the current cell as visited
  maze[*y][*x].type = VISITED;

  // Shuffle the directions
  int directions[4] = {NORTH, EAST, SOUTH, WEST};
  for (int i = 0; i < 4; i++) {
    int j = rand() % (4 - i);
    int temp = directions[i];
    directions[i] = directions[j];
    directions[j] = temp;
  }

  // Try each direction in a random order
  for (int i = 0; i < 4; i++) {
    int new_x = *x;
    int new_y = *y;

    // Get the next cell in the current direction
    switch (directions[i]) {
      case NORTH:
        new_y--;
        break;
      case EAST:
        new_x++;
        break;
      case SOUTH:
        new_y++;
        break;
      case WEST:
        new_x--;
        break;
    }

    // Check if the next cell is valid
    if (new_x >= 0 && new_x < width && new_y >= 0 && new_y < height && maze[new_y][new_x].type == UNVISITED) {
      // Remove the wall between the current cell and the next cell
      maze[*y][*x].walls[directions[i]] = 0;
      maze[new_y][new_x].walls[(directions[i] + 2) % 4] = 0;

      // Recursively generate the maze from the next cell
      *x = new_x;
      *y = new_y;
      generate_maze_recursive(maze, width, height, x, y);
    }
  }
}

int main() {
  // Generate a maze
  cell_t** maze = generate_maze(WIDTH, HEIGHT);

  // Print the maze to the console
  print_maze(maze, WIDTH, HEIGHT);

  // Free the memory allocated for the maze
  free_maze(maze, HEIGHT);

  return 0;
}