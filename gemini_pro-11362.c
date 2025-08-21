//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the robot's state
typedef struct {
  double x;
  double y;
  double theta;
} RobotState;

// Function to initialize the robot's state
void initRobotState(RobotState *state) {
  state->x = 0.0;
  state->y = 0.0;
  state->theta = 0.0;
}

// Function to update the robot's state based on its velocity and angular velocity
void updateRobotState(RobotState *state, double v, double w) {
  state->x += v * cos(state->theta);
  state->y += v * sin(state->theta);
  state->theta += w;
}

// Function to get the robot's position
void getRobotPosition(RobotState *state, double *x, double *y) {
  *x = state->x;
  *y = state->y;
}

// Function to set the robot's position
void setRobotPosition(RobotState *state, double x, double y) {
  state->x = x;
  state->y = y;
}

// Function to get the robot's orientation
double getRobotOrientation(RobotState *state) {
  return state->theta;
}

// Function to set the robot's orientation
void setRobotOrientation(RobotState *state, double theta) {
  state->theta = theta;
}

// Function to move the robot forward by a certain distance
void moveRobotForward(RobotState *state, double distance) {
  updateRobotState(state, distance, 0.0);
}

// Function to move the robot backward by a certain distance
void moveRobotBackward(RobotState *state, double distance) {
  updateRobotState(state, -distance, 0.0);
}

// Function to turn the robot left by a certain angle
void turnRobotLeft(RobotState *state, double angle) {
  updateRobotState(state, 0.0, angle);
}

// Function to turn the robot right by a certain angle
void turnRobotRight(RobotState *state, double angle) {
  updateRobotState(state, 0.0, -angle);
}

// Function to print the robot's state
void printRobotState(RobotState *state) {
  printf("Robot state:\n");
  printf("  x: %.2f\n", state->x);
  printf("  y: %.2f\n", state->y);
  printf("  theta: %.2f\n", state->theta);
}

// Main function
int main() {
  // Initialize the robot's state
  RobotState state;
  initRobotState(&state);

  // Print the initial robot state
  printf("Initial robot state:\n");
  printRobotState(&state);

  // Move the robot forward by 10 units
  moveRobotForward(&state, 10.0);

  // Turn the robot left by 90 degrees
  turnRobotLeft(&state, M_PI / 2);

  // Move the robot forward by 10 units
  moveRobotForward(&state, 10.0);

  // Turn the robot right by 90 degrees
  turnRobotRight(&state, M_PI / 2);

  // Print the final robot state
  printf("Final robot state:\n");
  printRobotState(&state);

  return 0;
}