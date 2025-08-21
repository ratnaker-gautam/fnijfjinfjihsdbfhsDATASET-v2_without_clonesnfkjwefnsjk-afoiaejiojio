//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius in kilometers
#define EARTH_RADIUS 6371

// Define the maximum speed of the car in kilometers per hour
#define MAX_SPEED 120

// Define the minimum speed of the car in kilometers per hour
#define MIN_SPEED 0

// Define the acceleration of the car in kilometers per hour per second
#define ACCELERATION 2

// Define the deceleration of the car in kilometers per hour per second
#define DECELERATION 1

// Define the maximum turn angle of the car in degrees
#define MAX_TURN_ANGLE 30

// Define the minimum turn angle of the car in degrees
#define MIN_TURN_ANGLE 0

// Define the car's current position in kilometers
struct position {
  double latitude;
  double longitude;
};

// Define the car's current speed in kilometers per hour
double speed;

// Define the car's current turn angle in degrees
double turn_angle;

// Initialize the car's starting position
struct position starting_position = {0.0, 0.0};

// Initialize the car's starting speed
double starting_speed = 0.0;

// Initialize the car's starting turn angle
double starting_turn_angle = 0.0;

// Main function
int main() {
  // Set the car's current position to the starting position
  struct position current_position = starting_position;

  // Set the car's current speed to the starting speed
  speed = starting_speed;

  // Set the car's current turn angle to the starting turn angle
  turn_angle = starting_turn_angle;

  // Main loop
  while (1) {
    // Get the user input
    char input = getchar();

    // Handle the user input
    switch (input) {
      case 'w':
        // Accelerate the car
        speed += ACCELERATION;
        if (speed > MAX_SPEED) {
          speed = MAX_SPEED;
        }
        break;
      case 's':
        // Decelerate the car
        speed -= DECELERATION;
        if (speed < MIN_SPEED) {
          speed = MIN_SPEED;
        }
        break;
      case 'a':
        // Turn the car left
        turn_angle -= 1;
        if (turn_angle < MIN_TURN_ANGLE) {
          turn_angle = MIN_TURN_ANGLE;
        }
        break;
      case 'd':
        // Turn the car right
        turn_angle += 1;
        if (turn_angle > MAX_TURN_ANGLE) {
          turn_angle = MAX_TURN_ANGLE;
        }
        break;
    }

    // Update the car's position
    double distance_traveled = speed * (1 / 3600);  // Convert speed from km/h to km/s
    double angle_in_radians = turn_angle * (M_PI / 180);  // Convert turn angle from degrees to radians
    current_position.latitude += distance_traveled * cos(angle_in_radians);
    current_position.longitude += distance_traveled * sin(angle_in_radians);

    // Print the car's current position
    printf("Latitude: %.6f, Longitude: %.6f\n", current_position.latitude, current_position.longitude);
  }

  return 0;
}