//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the robot's possible movements
#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4

// Define the robot's sensor readings
#define OBSTACLE 1
#define CLEAR 0

// Define the robot's state
struct robot {
  int x;
  int y;
  int direction;
};

// Initialize the robot's state
void init_robot(struct robot *r) {
  r->x = 0;
  r->y = 0;
  r->direction = FORWARD;
}

// Move the robot forward
void move_forward(struct robot *r) {
  switch (r->direction) {
    case FORWARD:
      r->y++;
      break;
    case BACKWARD:
      r->y--;
      break;
    case LEFT:
      r->x--;
      break;
    case RIGHT:
      r->x++;
      break;
  }
}

// Turn the robot left
void turn_left(struct robot *r) {
  r->direction = (r->direction + 1) % 4;
}

// Turn the robot right
void turn_right(struct robot *r) {
  r->direction = (r->direction - 1 + 4) % 4;
}

// Get the robot's sensor reading
int get_sensor_reading(struct robot *r) {
  switch (r->direction) {
    case FORWARD:
      return (r->y < 10) ? CLEAR : OBSTACLE;
    case BACKWARD:
      return (r->y > 0) ? CLEAR : OBSTACLE;
    case LEFT:
      return (r->x > 0) ? CLEAR : OBSTACLE;
    case RIGHT:
      return (r->x < 10) ? CLEAR : OBSTACLE;
  }
}

// Main function
int main() {
  // Initialize the robot
  struct robot r;
  init_robot(&r);

  // Set up the random number generator
  srand(time(NULL));

  // Move the robot around the room
  for (int i = 0; i < 100; i++) {
    // Get the robot's sensor reading
    int sensor_reading = get_sensor_reading(&r);

    // Decide what to do based on the sensor reading
    if (sensor_reading == OBSTACLE) {
      // If there is an obstacle in front of the robot, turn left or right
      if (rand() % 2 == 0) {
        turn_left(&r);
      } else {
        turn_right(&r);
      }
    } else {
      // If there is no obstacle in front of the robot, move forward
      move_forward(&r);
    }

    // Print the robot's state
    printf("Robot's state: (%d, %d, %d)\n", r.x, r.y, r.direction);
  }

  return 0;
}