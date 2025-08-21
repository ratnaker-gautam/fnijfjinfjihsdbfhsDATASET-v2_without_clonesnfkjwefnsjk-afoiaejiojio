//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

int maze[MAZE_HEIGHT][MAZE_WIDTH];

int main() {
  // Initialize the maze with walls
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  // Set the entrance and exit
  maze[0][0] = 0;
  maze[MAZE_HEIGHT - 1][MAZE_WIDTH - 1] = 0;

  // Generate the maze using a recursive backtracker
  srand(time(NULL));
  generate_maze(1, 1);

  // Print the maze
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      if (maze[i][j] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }

  return 0;
}

void generate_maze(int row, int col) {
  // Mark the current cell as visited
  maze[row][col] = 0;

  // Get a list of unvisited neighbors
  int neighbors[4];
  int num_neighbors = 0;
  if (row > 1 && maze[row - 1][col] == 1) {
    neighbors[num_neighbors++] = (row - 1) * MAZE_WIDTH + col;
  }
  if (col < MAZE_WIDTH - 1 && maze[row][col + 1] == 1) {
    neighbors[num_neighbors++] = row * MAZE_WIDTH + (col + 1);
  }
  if (row < MAZE_HEIGHT - 1 && maze[row + 1][col] == 1) {
    neighbors[num_neighbors++] = (row + 1) * MAZE_WIDTH + col;
  }
  if (col > 1 && maze[row][col - 1] == 1) {
    neighbors[num_neighbors++] = row * MAZE_WIDTH + (col - 1);
  }

  // If there are no unvisited neighbors, return
  if (num_neighbors == 0) {
    return;
  }

  // Choose a random neighbor and recursively generate the maze from that neighbor
  int next_neighbor = neighbors[rand() % num_neighbors];
  int next_row = next_neighbor / MAZE_WIDTH;
  int next_col = next_neighbor % MAZE_WIDTH;
  generate_maze(next_row, next_col);

  // Knock down the wall between the current cell and the chosen neighbor
  if (next_row == row - 1) {
    maze[row - 1][col] = 0;
  } else if (next_row == row + 1) {
    maze[row + 1][col] = 0;
  } else if (next_col == col - 1) {
    maze[row][col - 1] = 0;
  } else if (next_col == col + 1) {
    maze[row][col + 1] = 0;
  }
}