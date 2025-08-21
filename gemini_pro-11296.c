//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot states
#define IDLE 0
#define MOVING 1
#define STOPPED 2

// Robot commands
#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4
#define STOP 5

// Robot parameters
#define SPEED 10
#define TURN_SPEED 5

// Global variables
int state = IDLE;
int direction = 0;
int x = 0;
int y = 0;

// Function prototypes
void move_forward();
void move_backward();
void turn_left();
void turn_right();
void stop();

// Main program
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Main loop
  while (1) {
    // Get a random command
    int command = rand() % 5 + 1;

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

    // Print the robot's status
    printf("Robot status: state = %d, direction = %d, x = %d, y = %d\n", state, direction, x, y);
  }

  return 0;
}

// Function definitions

void move_forward() {
  if (state == IDLE) {
    state = MOVING;
    direction = 0;
    x += SPEED;
  }
}

void move_backward() {
  if (state == IDLE) {
    state = MOVING;
    direction = 180;
    x -= SPEED;
  }
}

void turn_left() {
  if (state == IDLE) {
    state = MOVING;
    direction -= TURN_SPEED;
    if (direction < 0) {
      direction += 360;
    }
  }
}

void turn_right() {
  if (state == IDLE) {
    state = MOVING;
    direction += TURN_SPEED;
    if (direction >= 360) {
      direction -= 360;
    }
  }
}

void stop() {
  if (state == MOVING) {
    state = STOPPED;
  }
}