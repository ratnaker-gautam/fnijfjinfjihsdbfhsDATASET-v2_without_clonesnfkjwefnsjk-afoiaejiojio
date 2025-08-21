//GEMINI-pro DATASET v1.0 Category: Educational ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rows and columns in the maze
#define ROWS 10
#define COLS 10

// Define the possible directions
#define UP 0
#define RIGHT 1
#define DOWN 2
#define LEFT 3

// Define the starting position
#define START_ROW 0
#define START_COL 0

// Define the goal position
#define GOAL_ROW (ROWS - 1)
#define GOAL_COL (COLS - 1)

// Define the maze
int maze[ROWS][COLS];

// Define the visited array
int visited[ROWS][COLS];

// Define the stack
int stack[ROWS * COLS];
int top = -1;

// Define the directions array
int directions[] = {UP, RIGHT, DOWN, LEFT};

// Function to generate a random maze
void generate_maze() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the maze
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      maze[i][j] = 1;
      visited[i][j] = 0;
    }
  }

  // Create the starting position
  maze[START_ROW][START_COL] = 0;
  visited[START_ROW][START_COL] = 1;

  // Create the goal position
  maze[GOAL_ROW][GOAL_COL] = 0;

  // Create the maze
  for (int i = 0; i < ROWS * COLS;) {
    // Get the current position
    int row = i / COLS;
    int col = i % COLS;

    // Get the unvisited neighbors
    int unvisited_neighbors = 0;
    for (int j = 0; j < 4; j++) {
      int neighbor_row = row + directions[j] / 2;
      int neighbor_col = col + directions[j] % 2;

      if (neighbor_row >= 0 && neighbor_row < ROWS && neighbor_col >= 0 && neighbor_col < COLS && !visited[neighbor_row][neighbor_col]) {
        unvisited_neighbors++;
      }
    }

    // If there are no unvisited neighbors, then backtrack
    if (unvisited_neighbors == 0) {
      i = stack[top--];
    } else {
      // Choose a random unvisited neighbor
      int j = rand() % unvisited_neighbors;

      for (int k = 0; k < 4; k++) {
        int neighbor_row = row + directions[k] / 2;
        int neighbor_col = col + directions[k] % 2;

        if (neighbor_row >= 0 && neighbor_row < ROWS && neighbor_col >= 0 && neighbor_col < COLS && !visited[neighbor_row][neighbor_col]) {
          if (j == 0) {
            maze[row][col] -= 2 << directions[k];
            maze[neighbor_row][neighbor_col] -= 2 >> directions[k];
            visited[neighbor_row][neighbor_col] = 1;
            stack[++top] = i;
            i = neighbor_row * COLS + neighbor_col;
            break;
          } else {
            j--;
          }
        }
      }
    }
  }
}

// Function to print the maze
void print_maze() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (maze[i][j] & 1) {
        printf("#");
      } else if (maze[i][j] & 2) {
        printf("-");
      } else if (maze[i][j] & 4) {
        printf("|");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

// Function to solve the maze
int solve_maze() {
  // Push the starting position onto the stack
  stack[++top] = START_ROW * COLS + START_COL;

  // While the stack is not empty
  while (top >= 0) {
    // Get the current position
    int row = stack[top] / COLS;
    int col = stack[top] % COLS;

    // If the current position is the goal position
    if (row == GOAL_ROW && col == GOAL_COL) {
      return 1;
    }

    // If the current position has not been visited
    if (!visited[row][col]) {
      // Mark the current position as visited
      visited[row][col] = 1;

      // Push the unvisited neighbors onto the stack
      for (int i = 0; i < 4; i++) {
        int neighbor_row = row + directions[i] / 2;
        int neighbor_col = col + directions[i] % 2;

        if (neighbor_row >= 0 && neighbor_row < ROWS && neighbor_col >= 0 && neighbor_col < COLS && !visited[neighbor_row][neighbor_col] && (maze[row][col] & (2 << directions[i]))) {
          stack[++top] = neighbor_row * COLS + neighbor_col;
        }
      }
    } else {
      // Backtrack
      stack[top--] = -1;
    }
  }

  // If the stack is empty, then the maze is unsolvable
  return 0;
}

int main() {
  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  // Solve the maze
  int solved = solve_maze();

  // Print the result
  if (solved) {
    printf("Maze solved!\n");
  } else {
    printf("Maze unsolvable!\n");
  }

  return 0;
}