//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the robot's starting position and orientation
double x = 0.0;
double y = 0.0;
double theta = 0.0;

// Define the robot's shape
int shape = 0;

// Define the robot's movement parameters
double speed = 1.0;
double turn_rate = 0.5;

// Define the obstacle map
int obstacles[100][100];

// Main function
int main() {
  // Initialize the obstacle map
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      obstacles[i][j] = 0;
    }
  }

  // Place an obstacle in the center of the map
  obstacles[50][50] = 1;

  // Main loop
  while (1) {
    // Get the user's input
    char input;
    scanf(" %c", &input);

    // Process the user's input
    switch (input) {
      case 'w':  // Move forward
        x += speed * cos(theta);
        y += speed * sin(theta);
        break;
      case 's':  // Move backward
        x -= speed * cos(theta);
        y -= speed * sin(theta);
        break;
      case 'a':  // Turn left
        theta -= turn_rate;
        break;
      case 'd':  // Turn right
        theta += turn_rate;
        break;
      case 'q':  // Quit
        return 0;
    }

    // Check if the robot has hit an obstacle
    if (obstacles[(int)x][(int)y] == 1) {
      printf("The robot has hit an obstacle!\n");
      return 0;
    }

    // Update the robot's shape
    shape = (shape + 1) % 4;

    // Draw the robot
    printf("The robot is at (%f, %f) with theta = %f and shape = %d\n", x, y, theta, shape);
  }

  return 0;
}