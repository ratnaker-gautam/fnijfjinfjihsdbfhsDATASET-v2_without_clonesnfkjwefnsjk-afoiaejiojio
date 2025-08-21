//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

// Robot's current position
int x = 0;
int y = 0;

// Robot's direction (0 = north, 1 = east, 2 = south, 3 = west)
int direction = 0;

// Array of obstacles (each obstacle is represented by a pair of coordinates)
int obstacles[10][2] = {
  {1, 2},
  {3, 4},
  {5, 6},
  {7, 8},
  {9, 10},
};

// Function to check if the robot is facing an obstacle
int is_obstacle_ahead() {
  switch (direction) {
    case 0:
      for (int i = 0; i < 10; i++) {
        if (obstacles[i][0] == x && obstacles[i][1] == y + 1) {
          return 1;
        }
      }
      break;
    case 1:
      for (int i = 0; i < 10; i++) {
        if (obstacles[i][0] == x + 1 && obstacles[i][1] == y) {
          return 1;
        }
      }
      break;
    case 2:
      for (int i = 0; i < 10; i++) {
        if (obstacles[i][0] == x && obstacles[i][1] == y - 1) {
          return 1;
        }
      }
      break;
    case 3:
      for (int i = 0; i < 10; i++) {
        if (obstacles[i][0] == x - 1 && obstacles[i][1] == y) {
          return 1;
        }
      }
      break;
  }

  return 0;
}

// Function to turn the robot left
void turn_left() {
  direction = (direction + 3) % 4;
}

// Function to turn the robot right
void turn_right() {
  direction = (direction + 1) % 4;
}

// Function to move the robot forward
void move_forward() {
  switch (direction) {
    case 0:
      y++;
      break;
    case 1:
      x++;
      break;
    case 2:
      y--;
      break;
    case 3:
      x--;
      break;
  }
}

// Function to print the robot's current position and direction
void print_robot_status() {
  printf("Robot position: (%d, %d)\n", x, y);
  printf("Robot direction: ");
  switch (direction) {
    case 0:
      printf("North\n");
      break;
    case 1:
      printf("East\n");
      break;
    case 2:
      printf("South\n");
      break;
    case 3:
      printf("West\n");
      break;
  }
}

// Main function
int main() {
  // Initialize the robot's position and direction
  x = 0;
  y = 0;
  direction = 0;

  // Print the initial robot status
  print_robot_status();

  // Move the robot forward until it encounters an obstacle
  while (!is_obstacle_ahead()) {
    move_forward();
  }

  // Print the final robot status
  print_robot_status();

  return 0;
}