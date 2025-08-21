//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define WIDTH 10
#define HEIGHT 10
#define GOAL_X (WIDTH - 1)
#define GOAL_Y (HEIGHT - 1)

// Cell types
#define WALL 0
#define VOID 1
#define VISITED 2

// Directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// The maze
int maze[HEIGHT][WIDTH];

// The frontier of cells to explore
struct FrontierCell {
  int x;
  int y;
};

struct FrontierCell frontier[WIDTH * HEIGHT];
int frontier_size = 0;

// The path to the goal
struct PathCell {
  int x;
  int y;
};

struct PathCell path[WIDTH * HEIGHT];
int path_size = 0;

// Function prototypes
void generate_maze();
void print_maze();
void find_path();
void print_path();

int main() {
  // Initialize the maze
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = WALL;
    }
  }

  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  // Find the path to the goal
  find_path();

  // Print the path
  print_path();

  return 0;
}

void generate_maze() {
  // Initialize the frontier
  struct FrontierCell start_cell = {0, 0};
  frontier[frontier_size++] = start_cell;

  // While the frontier is not empty
  while (frontier_size > 0) {
    // Get the next cell from the frontier
    struct FrontierCell current_cell = frontier[--frontier_size];

    // Mark the cell as visited
    maze[current_cell.y][current_cell.x] = VISITED;

    // If the cell is the goal, we're done
    if (current_cell.x == GOAL_X && current_cell.y == GOAL_Y) {
      return;
    }

    // Get the list of unvisited neighbors
    int neighbors[4];
    int num_neighbors = 0;
    if (current_cell.y > 0 && maze[current_cell.y - 1][current_cell.x] == WALL) {
      neighbors[num_neighbors++] = NORTH;
    }
    if (current_cell.x < WIDTH - 1 && maze[current_cell.y][current_cell.x + 1] == WALL) {
      neighbors[num_neighbors++] = EAST;
    }
    if (current_cell.y < HEIGHT - 1 && maze[current_cell.y + 1][current_cell.x] == WALL) {
      neighbors[num_neighbors++] = SOUTH;
    }
    if (current_cell.x > 0 && maze[current_cell.y][current_cell.x - 1] == WALL) {
      neighbors[num_neighbors++] = WEST;
    }

    // If there are no unvisited neighbors, continue
    if (num_neighbors == 0) {
      continue;
    }

    // Choose a random unvisited neighbor
    int neighbor_index = rand() % num_neighbors;
    int neighbor = neighbors[neighbor_index];

    // Add the neighbor to the frontier
    struct FrontierCell neighbor_cell;
    switch (neighbor) {
      case NORTH:
        neighbor_cell.x = current_cell.x;
        neighbor_cell.y = current_cell.y - 1;
        break;
      case EAST:
        neighbor_cell.x = current_cell.x + 1;
        neighbor_cell.y = current_cell.y;
        break;
      case SOUTH:
        neighbor_cell.x = current_cell.x;
        neighbor_cell.y = current_cell.y + 1;
        break;
      case WEST:
        neighbor_cell.x = current_cell.x - 1;
        neighbor_cell.y = current_cell.y;
        break;
    }
    frontier[frontier_size++] = neighbor_cell;

    // Break down the wall between the current cell and the neighbor
    switch (neighbor) {
      case NORTH:
        maze[current_cell.y][current_cell.x] = VOID;
        maze[current_cell.y - 1][current_cell.x] = VOID;
        break;
      case EAST:
        maze[current_cell.y][current_cell.x] = VOID;
        maze[current_cell.y][current_cell.x + 1] = VOID;
        break;
      case SOUTH:
        maze[current_cell.y][current_cell.x] = VOID;
        maze[current_cell.y + 1][current_cell.x] = VOID;
        break;
      case WEST:
        maze[current_cell.y][current_cell.x] = VOID;
        maze[current_cell.y][current_cell.x - 1] = VOID;
        break;
    }
  }
}

void print_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      switch (maze[i][j]) {
        case WALL:
          printf("#");
          break;
        case VOID:
          printf(" ");
          break;
        case VISITED:
          printf(".");
          break;
      }
    }
    printf("\n");
  }
}

void find_path() {
  // Initialize the path
  struct PathCell start_cell = {0, 0};
  path[path_size++] = start_cell;

  // While the path is not empty
  while (path_size > 0) {
    // Get the next cell from the path
    struct PathCell current_cell = path[--path_size];

    // If the cell is the goal, we're done
    if (current_cell.x == GOAL_X && current_cell.y == GOAL_Y) {
      return;
    }

    // Get the list of unvisited neighbors
    int neighbors[4];
    int num_neighbors = 0;
    if (current_cell.y > 0 && maze[current_cell.y - 1][current_cell.x] == VOID) {
      neighbors[num_neighbors++] = NORTH;
    }
    if (current_cell.x < WIDTH - 1 && maze[current_cell.y][current_cell.x + 1] == VOID) {
      neighbors[num_neighbors++] = EAST;
    }
    if (current_cell.y < HEIGHT - 1 && maze[current_cell.y + 1][current_cell.x] == VOID) {
      neighbors[num_neighbors++] = SOUTH;
    }
    if (current_cell.x > 0 && maze[current_cell.y][current_cell.x - 1] == VOID) {
      neighbors[num_neighbors++] = WEST;
    }

    // If there are no unvisited neighbors, continue
    if (num_neighbors == 0) {
      continue;
    }

    // Choose a random unvisited neighbor
    int neighbor_index = rand() % num_neighbors;
    int neighbor = neighbors[neighbor_index];

    // Add the neighbor to the path
    struct PathCell neighbor_cell;
    switch (neighbor) {
      case NORTH:
        neighbor_cell.x = current_cell.x;
        neighbor_cell.y = current_cell.y - 1;
        break;
      case EAST:
        neighbor_cell.x = current_cell.x + 1;
        neighbor_cell.y = current_cell.y;
        break;
      case SOUTH:
        neighbor_cell.x = current_cell.x;
        neighbor_cell.y = current_cell.y + 1;
        break;
      case WEST:
        neighbor_cell.x = current_cell.x - 1;
        neighbor_cell.y = current_cell.y;
        break;
    }
    path[path_size++] = neighbor_cell;
  }
}

void print_path() {
  for (int i = 0; i < path_size; i++) {
    printf("(%d, %d)\n", path[i].x, path[i].y);
  }
}