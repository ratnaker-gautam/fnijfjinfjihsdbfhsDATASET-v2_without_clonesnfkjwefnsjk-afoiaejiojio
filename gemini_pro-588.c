//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the robot's state
typedef struct {
  double x;      // X-coordinate of the robot
  double y;      // Y-coordinate of the robot
  double theta;  // Angle of the robot (in radians)
} RobotState;

// Define the robot's movement commands
typedef enum {
  MOVE_FORWARD,
  MOVE_BACKWARD,
  TURN_LEFT,
  TURN_RIGHT
} RobotCommand;

// Define the robot's movement parameters
typedef struct {
  double speed;       // Speed of the robot (in meters per second)
  double turn_speed;  // Turn speed of the robot (in radians per second)
} RobotParams;

// Initialize the robot's state
RobotState robot_state = {0.0, 0.0, 0.0};

// Initialize the robot's parameters
RobotParams robot_params = {1.0, 1.0};

// Execute a robot movement command
void execute_command(RobotCommand command) {
  switch (command) {
    case MOVE_FORWARD:
      robot_state.x += robot_params.speed * cos(robot_state.theta);
      robot_state.y += robot_params.speed * sin(robot_state.theta);
      break;
    case MOVE_BACKWARD:
      robot_state.x -= robot_params.speed * cos(robot_state.theta);
      robot_state.y -= robot_params.speed * sin(robot_state.theta);
      break;
    case TURN_LEFT:
      robot_state.theta -= robot_params.turn_speed;
      break;
    case TURN_RIGHT:
      robot_state.theta += robot_params.turn_speed;
      break;
  }
}

// Print the robot's state
void print_state() {
  printf("Robot state: x=%f, y=%f, theta=%f\n", robot_state.x, robot_state.y, robot_state.theta);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random sequence of movement commands
  RobotCommand commands[100];
  for (int i = 0; i < 100; i++) {
    commands[i] = rand() % 4;
  }

  // Execute the sequence of movement commands
  for (int i = 0; i < 100; i++) {
    execute_command(commands[i]);
  }

  // Print the final robot state
  print_state();

  return 0;
}