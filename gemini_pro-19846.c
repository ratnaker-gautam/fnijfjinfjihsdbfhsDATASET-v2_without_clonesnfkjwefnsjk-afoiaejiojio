//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 25
#define MAZE_HEIGHT 15

// The maze is represented as a 2D array of cells.
// Each cell can be either a wall or a path.
char maze[MAZE_WIDTH][MAZE_HEIGHT];

// The player's position in the maze.
int player_x = 1;
int player_y = 1;

// The exit position in the maze.
int exit_x = MAZE_WIDTH - 2;
int exit_y = MAZE_HEIGHT - 2;

// Function to generate a new maze.
void generate_maze() {
  // Initialize the maze to all walls.
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j] = '#';
    }
  }

  // Create a stack to keep track of the cells that have been visited.
  int stack[MAZE_WIDTH * MAZE_HEIGHT];
  int top = 0;

  // Push the starting cell onto the stack.
  stack[top++] = player_x + (player_y * MAZE_WIDTH);

  // While the stack is not empty, keep generating the maze.
  while (top > 0) {
    // Pop the top cell from the stack.
    int cell = stack[--top];

    // Get the x and y coordinates of the cell.
    int x = cell % MAZE_WIDTH;
    int y = cell / MAZE_WIDTH;

    // Mark the cell as a path.
    maze[x][y] = ' ';

    // Get a list of the neighboring cells.
    int neighbors[4];
    get_neighbors(x, y, neighbors);

    // Shuffle the list of neighbors.
    shuffle(neighbors, 4);

    // For each neighbor, add it to the stack if it is a valid path.
    for (int i = 0; i < 4; i++) {
      int neighbor_x = x + (neighbors[i] % 2);
      int neighbor_y = y + (neighbors[i] / 2);

      if (is_valid_path(neighbor_x, neighbor_y)) {
        stack[top++] = neighbor_x + (neighbor_y * MAZE_WIDTH);
      }
    }
  }
}

// Function to get the neighboring cells of a cell.
void get_neighbors(int x, int y, int neighbors[]) {
  neighbors[0] = x - 1;
  neighbors[1] = x + 1;
  neighbors[2] = y - 1;
  neighbors[3] = y + 1;
}

// Function to shuffle an array.
void shuffle(int array[], int size) {
  for (int i = 0; i < size; i++) {
    int j = rand() % size;
    int temp = array[i];
    array[i] = array[j];
    array[j] = temp;
  }
}

// Function to check if a cell is a valid path.
int is_valid_path(int x, int y) {
  return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[x][y] == '#';
}

// Function to print the maze to the console.
void print_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

// Main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Generate the maze.
  generate_maze();

  // Print the maze to the console.
  print_maze();

  return 0;
}