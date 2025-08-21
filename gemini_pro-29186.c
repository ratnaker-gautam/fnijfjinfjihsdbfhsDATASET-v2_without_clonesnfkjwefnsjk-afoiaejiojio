//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

// Define the robot's possible orientations and movements
typedef enum {NORTH, EAST, SOUTH, WEST} Orientation;
typedef enum {FORWARD, LEFT, RIGHT, BACKWARD} Movement;

// Define the robot's position and orientation
Orientation orientation = NORTH;
int x_coordinate = 0;
int y_coordinate = 0;

// Define the puzzle's grid
char grid[5][5] = {
  {'#', '#', '#', '#', '#'},
  {'#', ' ', ' ', ' ', '#'},
  {'#', ' ', '#', ' ', '#'},
  {'#', ' ', ' ', ' ', '#'},
  {'#', '#', '#', '#', '#'}
};

// Define the puzzle's goal position
int goal_x_coordinate = 4;
int goal_y_coordinate = 4;

// Function to print the robot's current position and orientation
void print_robot_state() {
  printf("Robot position: (%d, %d)\n", x_coordinate, y_coordinate);
  printf("Robot orientation: ");
  switch (orientation) {
    case NORTH:
      printf("NORTH\n");
      break;
    case EAST:
      printf("EAST\n");
      break;
    case SOUTH:
      printf("SOUTH\n");
      break;
    case WEST:
      printf("WEST\n");
      break;
  }
}

// Function to move the robot forward one step
void move_forward() {
  switch (orientation) {
    case NORTH:
      y_coordinate++;
      break;
    case EAST:
      x_coordinate++;
      break;
    case SOUTH:
      y_coordinate--;
      break;
    case WEST:
      x_coordinate--;
      break;
  }
}

// Function to turn the robot left
void turn_left() {
  switch (orientation) {
    case NORTH:
      orientation = WEST;
      break;
    case EAST:
      orientation = NORTH;
      break;
    case SOUTH:
      orientation = EAST;
      break;
    case WEST:
      orientation = SOUTH;
      break;
  }
}

// Function to turn the robot right
void turn_right() {
  switch (orientation) {
    case NORTH:
      orientation = EAST;
      break;
    case EAST:
      orientation = SOUTH;
      break;
    case SOUTH:
      orientation = WEST;
      break;
    case WEST:
      orientation = NORTH;
      break;
  }
}

// Function to check if the robot has reached the goal position
int is_goal_reached() {
  return (x_coordinate == goal_x_coordinate) && (y_coordinate == goal_y_coordinate);
}

// Function to solve the puzzle
void solve_puzzle() {
  // Loop until the robot reaches the goal position
  while (!is_goal_reached()) {
    // Print the robot's current position and orientation
    print_robot_state();

    // Check if the robot can move forward
    if (grid[y_coordinate][x_coordinate + 1] != '#') {
      move_forward();
    }
    // If the robot cannot move forward, turn left
    else {
      turn_left();
    }
  }

  // Print the robot's final position and orientation
  print_robot_state();

  // Congratulate the robot on solving the puzzle
  printf("Congratulations! The robot has solved the puzzle.\n");
}

int main() {
  // Solve the puzzle
  solve_puzzle();

  return 0;
}