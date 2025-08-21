//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the robot's position
int x = 0;
int y = 0;

// Define the robot's movement
int move_x = 0;
int move_y = 0;

// Define the robot's sensor
int sensor_value = 0;

// Define the robot's brain
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Set the robot's initial position
  x = 0;
  y = 0;

  // Set the robot's initial movement
  move_x = 0;
  move_y = 0;

  // Set the robot's initial sensor value
  sensor_value = 0;

  // Start the robot's brain loop
  while (1) {
    // Get the robot's sensor value
    sensor_value = rand() % 100;

    // If the sensor value is greater than 50, the robot moves forward
    if (sensor_value > 50) {
      move_x = 1;
      move_y = 1;
    } else {
      // Otherwise, the robot moves backward
      move_x = -1;
      move_y = -1;
    }

    // Update the robot's position
    x += move_x;
    y += move_y;

    // Print the robot's position
    printf("The robot is at position (%d, %d).\n", x, y);
  }

  return 0;
}