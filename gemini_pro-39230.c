//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: relaxed
#include <stdio.h>

// Define the number of rows and columns in the grid
#define ROWS 5
#define COLS 5

// Define the different types of cells in the grid
#define CELL_EMPTY 0
#define CELL_WALL 1
#define CELL_VISITED 2

// Define the different directions that the robot can move
#define DIR_UP 0
#define DIR_RIGHT 1
#define DIR_DOWN 2
#define DIR_LEFT 3

// Define the data structure for the robot
typedef struct {
  int row;
  int col;
  int dir;
} Robot;

// Create the grid
int grid[ROWS][COLS] = {
  {CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL},
  {CELL_WALL, CELL_EMPTY, CELL_WALL, CELL_EMPTY, CELL_WALL},
  {CELL_WALL, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_WALL},
  {CELL_WALL, CELL_EMPTY, CELL_WALL, CELL_EMPTY, CELL_WALL},
  {CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL}
};

// Create the robot
Robot robot = {1, 1, DIR_RIGHT};

// Function to print the grid
void print_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (grid[i][j] == CELL_WALL) {
        printf("#");
      } else if (grid[i][j] == CELL_EMPTY) {
        printf(" ");
      } else if (grid[i][j] == CELL_VISITED) {
        printf(".");
      }
    }
    printf("\n");
  }
}

// Function to move the robot forward one step
void move_forward() {
  switch (robot.dir) {
    case DIR_UP:
      robot.row--;
      break;
    case DIR_RIGHT:
      robot.col++;
      break;
    case DIR_DOWN:
      robot.row++;
      break;
    case DIR_LEFT:
      robot.col--;
      break;
  }
}

// Function to turn the robot left
void turn_left() {
  robot.dir = (robot.dir + 3) % 4;
}

// Function to turn the robot right
void turn_right() {
  robot.dir = (robot.dir + 1) % 4;
}

// Function to check if the robot is at the goal
int is_at_goal() {
  return robot.row == ROWS - 2 && robot.col == COLS - 2;
}

// Function to check if the robot can move forward
int can_move_forward() {
  switch (robot.dir) {
    case DIR_UP:
      return robot.row > 0 && grid[robot.row - 1][robot.col] != CELL_WALL;
    case DIR_RIGHT:
      return robot.col < COLS - 1 && grid[robot.row][robot.col + 1] != CELL_WALL;
    case DIR_DOWN:
      return robot.row < ROWS - 1 && grid[robot.row + 1][robot.col] != CELL_WALL;
    case DIR_LEFT:
      return robot.col > 0 && grid[robot.row][robot.col - 1] != CELL_WALL;
  }
  return 0;
}

// Function to solve the maze
void solve_maze() {
  // Mark the current cell as visited
  grid[robot.row][robot.col] = CELL_VISITED;

  // Print the grid
  print_grid();

  // Check if the robot is at the goal
  if (is_at_goal()) {
    printf("The robot has reached the goal!\n");
    return;
  }

  // Try to move forward
  if (can_move_forward()) {
    move_forward();
    solve_maze();
  } else {
    // Try to turn left
    turn_left();
    solve_maze();

    // Try to turn right
    turn_right();
    solve_maze();
  }

  // If none of the above worked, backtrack
  grid[robot.row][robot.col] = CELL_EMPTY;
}

int main() {
  // Solve the maze
  solve_maze();

  return 0;
}