//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot movement commands
#define MOVE_FORWARD 1
#define MOVE_BACKWARD 2
#define TURN_LEFT 3
#define TURN_RIGHT 4
#define STOP 5

// Robot facing directions
#define NORTH 1
#define EAST 2
#define SOUTH 3
#define WEST 4

// Global variables
int x = 0; // Robot's X coordinate
int y = 0; // Robot's Y coordinate
int direction = NORTH; // Robot's facing direction

// Function to move the robot forward
void move_forward() {
  switch (direction) {
    case NORTH:
      y++;
      break;
    case EAST:
      x++;
      break;
    case SOUTH:
      y--;
      break;
    case WEST:
      x--;
      break;
  }
}

// Function to move the robot backward
void move_backward() {
  switch (direction) {
    case NORTH:
      y--;
      break;
    case EAST:
      x--;
      break;
    case SOUTH:
      y++;
      break;
    case WEST:
      x++;
      break;
  }
}

// Function to turn the robot left
void turn_left() {
  direction = (direction + 3) % 4 + 1;
}

// Function to turn the robot right
void turn_right() {
  direction = (direction + 1) % 4 + 1;
}

// Function to stop the robot
void stop() {
  // Do nothing
}

// Function to print the robot's current status
void print_status() {
  printf("Robot is at (%d, %d) facing %s\n", x, y, direction == NORTH ? "north" : direction == EAST ? "east" : direction == SOUTH ? "south" : "west");
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create an array of robot movement commands
  int commands[] = {MOVE_FORWARD, MOVE_BACKWARD, TURN_LEFT, TURN_RIGHT, STOP};

  // Loop through the array of commands and execute them
  for (int i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
    switch (commands[i]) {
      case MOVE_FORWARD:
        move_forward();
        break;
      case MOVE_BACKWARD:
        move_backward();
        break;
      case TURN_LEFT:
        turn_left();
        break;
      case TURN_RIGHT:
        turn_right();
        break;
      case STOP:
        stop();
        break;
    }

    // Print the robot's current status
    print_status();
  }

  return 0;
}