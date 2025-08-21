//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot movement directions
#define FORWARD 0
#define BACKWARD 1
#define LEFT 2
#define RIGHT 3

// Robot movement speeds
#define SLOW 0
#define MEDIUM 1
#define FAST 2

// Define the robot's position and orientation
int x = 0;
int y = 0;
int orientation = FORWARD;

// Function to move the robot forward
void move_forward(int speed) {
  switch (speed) {
    case SLOW:
      x++;
      break;
    case MEDIUM:
      x += 2;
      break;
    case FAST:
      x += 3;
      break;
  }
}

// Function to move the robot backward
void move_backward(int speed) {
  switch (speed) {
    case SLOW:
      x--;
      break;
    case MEDIUM:
      x -= 2;
      break;
    case FAST:
      x -= 3;
      break;
  }
}

// Function to turn the robot left
void turn_left() {
  orientation = (orientation + 1) % 4;
}

// Function to turn the robot right
void turn_right() {
  orientation = (orientation - 1) % 4;
}

// Function to print the robot's position and orientation
void print_robot_status() {
  printf("Robot position: (%d, %d)\n", x, y);
  switch (orientation) {
    case FORWARD:
      printf("Robot orientation: Forward\n");
      break;
    case BACKWARD:
      printf("Robot orientation: Backward\n");
      break;
    case LEFT:
      printf("Robot orientation: Left\n");
      break;
    case RIGHT:
      printf("Robot orientation: Right\n");
      break;
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Move the robot in a random direction for a random number of steps
  for (int i = 0; i < 10; i++) {
    int direction = rand() % 4;
    int speed = rand() % 3;

    switch (direction) {
      case FORWARD:
        move_forward(speed);
        break;
      case BACKWARD:
        move_backward(speed);
        break;
      case LEFT:
        turn_left();
        break;
      case RIGHT:
        turn_right();
        break;
    }

    // Print the robot's position and orientation
    print_robot_status();
  }

  return 0;
}