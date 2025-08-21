//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the dimensions of the maze
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the possible directions of movement
enum direction {
  UP,
  DOWN,
  LEFT,
  RIGHT
};

// Define the structure of a maze cell
typedef struct cell {
  bool visited;
  bool wall[4]; // 0: up, 1: down, 2: left, 3: right
} cell;

// Create a new maze
cell maze[MAZE_WIDTH][MAZE_HEIGHT];

// Initialize the maze
void init_maze() {
  // Set all cells to unvisited
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j].visited = false;
    }
  }

  // Set the walls of the maze
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      // Set the top wall
      if (i == 0) {
        maze[i][j].wall[0] = true;
      }

      // Set the bottom wall
      if (i == MAZE_WIDTH - 1) {
        maze[i][j].wall[1] = true;
      }

      // Set the left wall
      if (j == 0) {
        maze[i][j].wall[2] = true;
      }

      // Set the right wall
      if (j == MAZE_HEIGHT - 1) {
        maze[i][j].wall[3] = true;
      }
    }
  }
}

// Print the maze
void print_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      // Print the top wall
      if (maze[i][j].wall[0]) {
        printf("+---");
      } else {
        printf("+   ");
      }
    }
    printf("+\n");

    // Print the left wall and the cell
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      if (maze[i][j].wall[2]) {
        printf("|   ");
      } else {
        printf("    ");
      }

      if (maze[i][j].visited) {
        printf(" * ");
      } else {
        printf("   ");
      }
    }
    printf("|\n");
  }

  // Print the bottom wall
  for (int i = 0; i < MAZE_WIDTH; i++) {
    printf("+---");
  }
  printf("+\n");
}

// Find a path through the maze using a depth-first search
bool find_path(int x, int y) {
  // Mark the current cell as visited
  maze[x][y].visited = true;

  // Check if we have reached the goal
  if (x == MAZE_WIDTH - 1 && y == MAZE_HEIGHT - 1) {
    return true;
  }

  // Try all possible directions
  for (int i = 0; i < 4; i++) {
    // Get the next cell in the current direction
    int next_x = x;
    int next_y = y;
    switch (i) {
      case UP:
        next_y--;
        break;
      case DOWN:
        next_y++;
        break;
      case LEFT:
        next_x--;
        break;
      case RIGHT:
        next_x++;
        break;
    }

    // Check if the next cell is valid and unvisited
    if (next_x >= 0 && next_x < MAZE_WIDTH && next_y >= 0 && next_y < MAZE_HEIGHT && !maze[next_x][next_y].visited && !maze[next_x][next_y].wall[i]) {
      // Recursively search the next cell
      if (find_path(next_x, next_y)) {
        return true;
      }
    }
  }

  // No path found in this direction, backtrack
  maze[x][y].visited = false;
  return false;
}

int main() {
  // Initialize the maze
  init_maze();

  // Find a path through the maze
  if (find_path(0, 0)) {
    printf("Path found!\n");
    print_maze();
  } else {
    printf("No path found.\n");
  }

  return 0;
}