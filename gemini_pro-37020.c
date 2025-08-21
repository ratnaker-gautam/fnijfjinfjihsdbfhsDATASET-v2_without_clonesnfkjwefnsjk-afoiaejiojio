//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot movement constants
#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4
#define STOP 0

// Global variables
int x, y;  // Robot's current position
int direction;  // Robot's current direction

// Function to move the robot forward
void move_forward() {
  switch (direction) {
    case FORWARD:
      y++;
      break;
    case BACKWARD:
      y--;
      break;
    case LEFT:
      x--;
      break;
    case RIGHT:
      x++;
      break;
  }
}

// Function to move the robot backward
void move_backward() {
  switch (direction) {
    case FORWARD:
      y--;
      break;
    case BACKWARD:
      y++;
      break;
    case LEFT:
      x++;
      break;
    case RIGHT:
      x--;
      break;
  }
}

// Function to turn the robot left
void turn_left() {
  direction = (direction - 1) % 4 + 1;
}

// Function to turn the robot right
void turn_right() {
  direction = (direction + 1) % 4 + 1;
}

// Function to stop the robot
void stop() {
  direction = STOP;
}

// Main function
int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Set the robot's initial position and direction
  x = 0;
  y = 0;
  direction = FORWARD;

  // Move the robot around randomly for 100 steps
  for (int i = 0; i < 100; i++) {
    // Generate a random movement command
    int command = rand() % 5;

    // Execute the command
    switch (command) {
      case FORWARD:
        move_forward();
        break;
      case BACKWARD:
        move_backward();
        break;
      case LEFT:
        turn_left();
        break;
      case RIGHT:
        turn_right();
        break;
      case STOP:
        stop();
        break;
    }

    // Print the robot's current position and direction
    printf("Robot position: (%d, %d)\n", x, y);
    printf("Robot direction: ");
    switch (direction) {
      case FORWARD:
        printf("FORWARD\n");
        break;
      case BACKWARD:
        printf("BACKWARD\n");
        break;
      case LEFT:
        printf("LEFT\n");
        break;
      case RIGHT:
        printf("RIGHT\n");
        break;
      case STOP:
        printf("STOP\n");
        break;
    }
  }

  return 0;
}