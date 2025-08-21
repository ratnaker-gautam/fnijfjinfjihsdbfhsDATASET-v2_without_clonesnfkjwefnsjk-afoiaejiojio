//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maze size
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the possible directions
typedef enum {
  UP,
  DOWN,
  LEFT,
  RIGHT
} Direction;

// Define the maze structure
typedef struct {
  char maze[MAZE_WIDTH][MAZE_HEIGHT];
  int start_x;
  int start_y;
  int end_x;
  int end_y;
} Maze;

// Function to initialize the maze
void init_maze(Maze *maze) {
  // Set the maze walls
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze->maze[i][j] = '#';
    }
  }

  // Set the start and end positions
  maze->start_x = 0;
  maze->start_y = 0;
  maze->end_x = MAZE_WIDTH - 1;
  maze->end_y = MAZE_HEIGHT - 1;

  // Create a path through the maze
  maze->maze[1][0] = ' ';
  maze->maze[1][1] = ' ';
  maze->maze[1][2] = ' ';
  maze->maze[2][2] = ' ';
  maze->maze[2][3] = ' ';
  maze->maze[2][4] = ' ';
  maze->maze[3][4] = ' ';
  maze->maze[3][5] = ' ';
  maze->maze[3][6] = ' ';
  maze->maze[4][6] = ' ';
  maze->maze[4][7] = ' ';
  maze->maze[4][8] = ' ';
  maze->maze[5][8] = ' ';
  maze->maze[5][9] = ' ';
  maze->maze[6][9] = ' ';
  maze->maze[7][9] = ' ';
  maze->maze[7][8] = ' ';
  maze->maze[7][7] = ' ';
  maze->maze[8][7] = ' ';
  maze->maze[8][6] = ' ';
  maze->maze[9][6] = ' ';
  maze->maze[9][5] = ' ';
  maze->maze[9][4] = ' ';
  maze->maze[8][4] = ' ';
  maze->maze[8][3] = ' ';
  maze->maze[8][2] = ' ';
  maze->maze[7][2] = ' ';
  maze->maze[7][1] = ' ';
  maze->maze[7][0] = ' ';
}

// Function to print the maze
void print_maze(Maze *maze) {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      printf("%c", maze->maze[i][j]);
    }
    printf("\n");
  }
}

// Function to find a path through the maze using a depth-first search
bool find_path(Maze *maze, int x, int y) {
  // Check if we have reached the end of the maze
  if (x == maze->end_x && y == maze->end_y) {
    return true;
  }

  // Mark the current cell as visited
  maze->maze[x][y] = '*';

  // Try all possible directions
  for (Direction direction = UP; direction <= RIGHT; direction++) {
    int next_x, next_y;

    switch (direction) {
      case UP:
        next_x = x - 1;
        next_y = y;
        break;
      case DOWN:
        next_x = x + 1;
        next_y = y;
        break;
      case LEFT:
        next_x = x;
        next_y = y - 1;
        break;
      case RIGHT:
        next_x = x;
        next_y = y + 1;
        break;
    }

    // Check if the next cell is valid
    if (next_x >= 0 && next_x < MAZE_WIDTH && next_y >= 0 && next_y < MAZE_HEIGHT && maze->maze[next_x][next_y] != '#') {
      // Recursively search for a path from the next cell
      if (find_path(maze, next_x, next_y)) {
        return true;
      }
    }
  }

  // If no path was found, unmark the current cell as visited
  maze->maze[x][y] = ' ';

  // Return false to indicate that no path was found
  return false;
}

// Main function
int main() {
  // Initialize the maze
  Maze maze;
  init_maze(&maze);

  // Print the maze
  printf("Initial maze:\n");
  print_maze(&maze);

  // Find a path through the maze
  bool path_found = find_path(&maze, maze.start_x, maze.start_y);

  // Print the maze with the path
  printf("\nMaze with path:\n");
  print_maze(&maze);

  // Return 0 to indicate success
  return 0;
}