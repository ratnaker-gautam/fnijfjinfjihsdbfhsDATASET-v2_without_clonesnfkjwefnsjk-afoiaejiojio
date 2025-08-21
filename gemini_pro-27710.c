//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Define the maze dimensions
#define NUM_ROWS 5
#define NUM_COLS 5

// Define the maze characters
#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

// Define the maximum number of steps allowed
#define MAX_STEPS 100

// Define the four possible directions of movement
#define UP 0
#define RIGHT 1
#define DOWN 2
#define LEFT 3

// Create a struct to represent a maze cell
typedef struct cell {
  char c;
  int visited;
  int steps;
} cell;

// Create a 2D array to represent the maze
cell maze[NUM_ROWS][NUM_COLS];

// Function to print the maze
void print_maze() {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%c", maze[i][j].c);
    }
    printf("\n");
  }
}

// Function to find the starting cell
void find_start(int *start_row, int *start_col) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      if (maze[i][j].c == START) {
        *start_row = i;
        *start_col = j;
        return;
      }
    }
  }
}

// Function to find the ending cell
void find_end(int *end_row, int *end_col) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      if (maze[i][j].c == END) {
        *end_row = i;
        *end_col = j;
        return;
      }
    }
  }
}

// Function to check if a cell is valid
int is_valid(int row, int col) {
  // Check if the cell is within the maze bounds
  if (row < 0 || row >= NUM_ROWS || col < 0 || col >= NUM_COLS) {
    return 0;
  }

  // Check if the cell is not a wall
  if (maze[row][col].c == WALL) {
    return 0;
  }

  // Check if the cell has not been visited
  if (maze[row][col].visited) {
    return 0;
  }

  return 1;
}

// Function to find the next cell in a given direction
void next_cell(int *next_row, int *next_col, int direction, int row, int col) {
  switch (direction) {
    case UP:
      *next_row = row - 1;
      *next_col = col;
      break;
    case RIGHT:
      *next_row = row;
      *next_col = col + 1;
      break;
    case DOWN:
      *next_row = row + 1;
      *next_col = col;
      break;
    case LEFT:
      *next_row = row;
      *next_col = col - 1;
      break;
  }
}

// Function to find a path through the maze
int find_path(int row, int col, int end_row, int end_col) {
  // Check if we have reached the end of the maze
  if (row == end_row && col == end_col) {
    return 1;
  }

  // Check if we have exceeded the maximum number of steps
  if (maze[row][col].steps > MAX_STEPS) {
    return 0;
  }

  // Mark the cell as visited
  maze[row][col].visited = 1;

  // Try all four directions
  for (int direction = 0; direction < 4; direction++) {
    int next_row, next_col;
    next_cell(&next_row, &next_col, direction, row, col);

    // Check if the next cell is valid
    if (is_valid(next_row, next_col)) {
      // Increment the number of steps
      maze[next_row][next_col].steps = maze[row][col].steps + 1;

      // Recursively call find_path()
      if (find_path(next_row, next_col, end_row, end_col)) {
        return 1;
      }
    }
  }

  // We did not find a path, so unmark the cell as visited
  maze[row][col].visited = 0;

  return 0;
}

int main() {
  // Create the maze
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      maze[i][j].c = PATH;
      maze[i][j].visited = 0;
      maze[i][j].steps = 0;
    }
  }

  // Set the starting and ending cells
  int start_row, start_col, end_row, end_col;
  find_start(&start_row, &start_col);
  find_end(&end_row, &end_col);

  // Find a path through the maze
  if (find_path(start_row, start_col, end_row, end_col)) {
    printf("Path found!\n");
    print_maze();
  } else {
    printf("No path found.\n");
  }

  return 0;
}