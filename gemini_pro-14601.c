//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define PI 3.14159265358979323846

// Define the robot's maximum speed and turning radius
#define MAX_SPEED 10
#define MAX_TURNING_RADIUS 1

// Define the robot's sensor readings
#define SENSOR_READING_LEFT 10
#define SENSOR_READING_RIGHT 12

// The first function is the main function, which is the entry point of the program.
int main() {
    // Declare the robot's position, orientation, and speed.
    double x = 0, y = 0, theta = 0, speed = 0;

    // The main loop of the program.
    while (1) {
          // Read the robot's sensor readings.
          int sensor_reading_left = SENSOR_READING_LEFT;
          int sensor_reading_right = SENSOR_READING_RIGHT;

          // Set the maximum speed option
          if (speed > MAX_SPEED){
            speed = MAX_SPEED;
          }
          else if (speed < 0){
            speed = 0;
          }
          // Set the maximum turning radius option
          if (theta > MAX_TURNING_RADIUS) {
            theta = MAX_TURNING_RADIUS;
          }
          if (theta < -MAX_TURNING_RADIUS) {
            theta = -MAX_TURNING_RADIUS;
          }
          // Update the robot's position, orientation, and speed.
          x += speed * cos(theta);
          y += speed * sin(theta);
          theta += sensor_reading_left - sensor_reading_right;

          // Print the robot's position, orientation, and speed.
          printf("x = %f, y = %f, theta = %f, speed = %f\n", x, y, theta, speed);
    }

    // Return 0 to indicate that the program has terminated successfully.
    return 0;
}