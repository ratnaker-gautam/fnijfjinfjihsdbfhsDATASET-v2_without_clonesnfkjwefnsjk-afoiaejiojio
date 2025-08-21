//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the robot's movement commands
#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4

// Define the robot's sensor readings
#define OBSTACLE_AHEAD 1
#define OBSTACLE_LEFT 2
#define OBSTACLE_RIGHT 3
#define OBSTACLE_BEHIND 4
#define NO_OBSTACLE 0

// Define the robot's state
#define EXPLORING 1
#define FOLLOWING_WALL 2
#define RETURNING_TO_START 3

// Define the robot's parameters
#define SPEED 1
#define TURN_ANGLE 45
#define SENSOR_RANGE 10

// Define the environment
#define ENVIRONMENT_SIZE 100

// Create the robot
struct robot {
  int x;
  int y;
  int direction;
  int state;
};

// Create the environment
int environment[ENVIRONMENT_SIZE][ENVIRONMENT_SIZE];

// Initialize the robot
void initialize_robot(struct robot *robot) {
  robot->x = 0;
  robot->y = 0;
  robot->direction = 0;
  robot->state = EXPLORING;
}

// Initialize the environment
void initialize_environment() {
  for (int i = 0; i < ENVIRONMENT_SIZE; i++) {
    for (int j = 0; j < ENVIRONMENT_SIZE; j++) {
      environment[i][j] = NO_OBSTACLE;
    }
  }
}

// Get the sensor readings
int get_sensor_readings(struct robot *robot) {
  int sensor_readings = 0;

  // Check for obstacles ahead
  if (environment[robot->x + SPEED][robot->y] == OBSTACLE_AHEAD) {
    sensor_readings |= OBSTACLE_AHEAD;
  }

  // Check for obstacles to the left
  if (environment[robot->x][robot->y - SPEED] == OBSTACLE_LEFT) {
    sensor_readings |= OBSTACLE_LEFT;
  }

  // Check for obstacles to the right
  if (environment[robot->x][robot->y + SPEED] == OBSTACLE_RIGHT) {
    sensor_readings |= OBSTACLE_RIGHT;
  }

  // Check for obstacles behind
  if (environment[robot->x - SPEED][robot->y] == OBSTACLE_BEHIND) {
    sensor_readings |= OBSTACLE_BEHIND;
  }

  return sensor_readings;
}

// Move the robot
void move_robot(struct robot *robot) {
  switch (robot->direction) {
    case FORWARD:
      robot->x += SPEED;
      break;
    case BACKWARD:
      robot->x -= SPEED;
      break;
    case LEFT:
      robot->y -= SPEED;
      break;
    case RIGHT:
      robot->y += SPEED;
      break;
  }
}

// Turn the robot
void turn_robot(struct robot *robot, int direction) {
  robot->direction += direction;
  robot->direction %= 4;
}

// Update the robot's state
void update_robot_state(struct robot *robot, int sensor_readings) {
  switch (robot->state) {
    case EXPLORING:
      if (sensor_readings & OBSTACLE_AHEAD) {
        robot->state = FOLLOWING_WALL;
      }
      break;
    case FOLLOWING_WALL:
      if (sensor_readings & OBSTACLE_LEFT) {
        turn_robot(robot, RIGHT);
      } else if (sensor_readings & OBSTACLE_RIGHT) {
        turn_robot(robot, LEFT);
      } else if (sensor_readings & OBSTACLE_AHEAD) {
        robot->state = RETURNING_TO_START;
      }
      break;
    case RETURNING_TO_START:
      if (sensor_readings & OBSTACLE_BEHIND) {
        turn_robot(robot, LEFT);
      } else if (sensor_readings & OBSTACLE_LEFT) {
        turn_robot(robot, RIGHT);
      } else if (sensor_readings & OBSTACLE_RIGHT) {
        turn_robot(robot, LEFT);
      }
      break;
  }
}

// Run the robot
void run_robot(struct robot *robot) {
  while (robot->state != RETURNING_TO_START) {
    int sensor_readings = get_sensor_readings(robot);
    update_robot_state(robot, sensor_readings);
    move_robot(robot);
  }
}

// Print the environment
void print_environment() {
  for (int i = 0; i < ENVIRONMENT_SIZE; i++) {
    for (int j = 0; j < ENVIRONMENT_SIZE; j++) {
      printf("%d", environment[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the robot
  struct robot robot;
  initialize_robot(&robot);

  // Initialize the environment
  initialize_environment();

  // Run the robot
  run_robot(&robot);

  // Print the environment
  print_environment();

  return 0;
}