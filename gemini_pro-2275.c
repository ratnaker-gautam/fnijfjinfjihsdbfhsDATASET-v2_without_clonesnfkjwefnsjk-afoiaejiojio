//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the robot's dimensions
#define ROBOT_LENGTH 10.0
#define ROBOT_WIDTH 5.0

// Define the robot's maximum speed
#define ROBOT_MAX_SPEED 10.0

// Define the robot's current position
double robot_x = 0.0;
double robot_y = 0.0;

// Define the robot's current orientation
double robot_theta = 0.0;

// Define the robot's current speed
double robot_speed = 0.0;

// Function to move the robot forward
void move_forward(double distance) {
  // Calculate the new robot position
  robot_x += distance * cos(robot_theta);
  robot_y += distance * sin(robot_theta);

  // Update the robot's speed
  robot_speed = distance / 1.0;
}

// Function to move the robot backward
void move_backward(double distance) {
  // Calculate the new robot position
  robot_x -= distance * cos(robot_theta);
  robot_y -= distance * sin(robot_theta);

  // Update the robot's speed
  robot_speed = -distance / 1.0;
}

// Function to turn the robot left
void turn_left(double angle) {
  // Calculate the new robot orientation
  robot_theta += angle;

  // Update the robot's speed
  robot_speed = 0.0;
}

// Function to turn the robot right
void turn_right(double angle) {
  // Calculate the new robot orientation
  robot_theta -= angle;

  // Update the robot's speed
  robot_speed = 0.0;
}

// Main function
int main() {
  // Initialize the robot's position and orientation
  robot_x = 0.0;
  robot_y = 0.0;
  robot_theta = 0.0;

  // Move the robot forward
  move_forward(10.0);

  // Turn the robot left
  turn_left(90.0);

  // Move the robot forward
  move_forward(10.0);

  // Turn the robot right
  turn_right(90.0);

  // Move the robot forward
  move_forward(10.0);

  // Turn the robot left
  turn_left(90.0);

  // Move the robot forward
  move_forward(10.0);

  // Turn the robot right
  turn_right(90.0);

  // Print the robot's final position and orientation
  printf("Robot position: (%f, %f)\n", robot_x, robot_y);
  printf("Robot orientation: %f\n", robot_theta);

  return 0;
}