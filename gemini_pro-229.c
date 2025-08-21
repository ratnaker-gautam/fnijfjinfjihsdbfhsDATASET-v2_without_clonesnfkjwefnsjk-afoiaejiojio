//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_SIZE 10
#define WALL '#'
#define SPACE ' '
#define START 'S'
#define FINISH 'F'

char maze[MAZE_SIZE][MAZE_SIZE];
int visited[MAZE_SIZE][MAZE_SIZE];
int path[MAZE_SIZE][MAZE_SIZE];

int main() {
  // Initialize the maze.
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j] = WALL;
      visited[i][j] = 0;
      path[i][j] = 0;
    }
  }

  // Set the start and finish positions.
  maze[0][0] = START;
  maze[MAZE_SIZE - 1][MAZE_SIZE - 1] = FINISH;

  // Solve the maze.
  if (solve_maze(0, 0)) {
    // Print the solution.
    for (int i = 0; i < MAZE_SIZE; i++) {
      for (int j = 0; j < MAZE_SIZE; j++) {
        if (path[i][j] == 1) {
          printf("%c", SPACE);
        } else {
          printf("%c", maze[i][j]);
        }
      }
      printf("\n");
    }
  } else {
    // No solution found.
    printf("No solution found.\n");
  }

  return 0;
}

int solve_maze(int x, int y) {
  // Check if we have reached the finish.
  if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
    return 1;
  }

  // Check if we have already visited this cell.
  if (visited[x][y] == 1) {
    return 0;
  }

  // Mark this cell as visited.
  visited[x][y] = 1;

  // Try all possible moves from this cell.
  int moves[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
  for (int i = 0; i < 4; i++) {
    int nx = x + moves[i][0];
    int ny = y + moves[i][1];

    // Check if the move is valid.
    if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE && maze[nx][ny] != WALL) {
      // Make the move.
      path[nx][ny] = 1;
      if (solve_maze(nx, ny)) {
        return 1;
      }
      // Backtrack.
      path[nx][ny] = 0;
    }
  }

  // No solution found from this cell.
  return 0;
}