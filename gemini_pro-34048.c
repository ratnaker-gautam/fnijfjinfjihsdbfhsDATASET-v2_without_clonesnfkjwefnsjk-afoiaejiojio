//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the robot's state
typedef struct {
  double x;
  double y;
  double theta;
} robot_state;

// Define the robot's movement commands
typedef enum {
  FORWARD,
  BACKWARD,
  LEFT,
  RIGHT,
  STOP
} movement_command;

// Define the robot's movement parameters
typedef struct {
  double linear_velocity;
  double angular_velocity;
} movement_parameters;

// Initialize the robot's state
robot_state robot_init(double x, double y, double theta) {
  robot_state robot;
  robot.x = x;
  robot.y = y;
  robot.theta = theta;
  return robot;
}

// Update the robot's state based on a movement command and movement parameters
robot_state robot_update(robot_state robot, movement_command command, movement_parameters parameters) {
  switch (command) {
    case FORWARD:
      robot.x += parameters.linear_velocity * cos(robot.theta);
      robot.y += parameters.linear_velocity * sin(robot.theta);
      break;
    case BACKWARD:
      robot.x -= parameters.linear_velocity * cos(robot.theta);
      robot.y -= parameters.linear_velocity * sin(robot.theta);
      break;
    case LEFT:
      robot.theta -= parameters.angular_velocity;
      break;
    case RIGHT:
      robot.theta += parameters.angular_velocity;
      break;
    case STOP:
      break;
  }
  return robot;
}

// Print the robot's state
void robot_print(robot_state robot) {
  printf("Robot state: (x, y, theta) = (%.2f, %.2f, %.2f)\n", robot.x, robot.y, robot.theta);
}

// Main function
int main() {
  // Initialize the robot's state
  robot_state robot = robot_init(0.0, 0.0, 0.0);

  // Define the robot's movement parameters
  movement_parameters parameters;
  parameters.linear_velocity = 1.0;
  parameters.angular_velocity = 0.5;

  // Define a sequence of movement commands
  movement_command commands[] = {FORWARD, LEFT, RIGHT, BACKWARD, STOP};

  // Execute the movement commands
  for (int i = 0; i < sizeof(commands) / sizeof(movement_command); i++) {
    robot = robot_update(robot, commands[i], parameters);
    robot_print(robot);
  }

  return 0;
}