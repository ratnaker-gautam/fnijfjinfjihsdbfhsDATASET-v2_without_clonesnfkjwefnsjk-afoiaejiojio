//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Romeo and Juliet style C Remote control Vehicle Simulation example program

// Romeo and Juliet style C program
// This program simulates a remote control vehicle.
// The user can control the vehicle's speed and direction.
// The vehicle can move forward, backward, left, and right.
// The user can also stop the vehicle.

// Define the vehicle's speed and direction.
int speed = 0;
int direction = 0;

// Define the vehicle's position.
int x = 0;
int y = 0;

// Define the vehicle's remote control.
int remoteControl = 0;

// Main function
int main() {
  // Initialize the vehicle's speed and direction.
  speed = 0;
  direction = 0;

  // Initialize the vehicle's position.
  x = 0;
  y = 0;

  // Initialize the vehicle's remote control.
  remoteControl = 0;

  // Main loop
  while (1) {
    // Get the user's input.
    remoteControl = getchar();

    // Check the user's input.
    switch (remoteControl) {
      case 'w':
        // Move the vehicle forward.
        speed++;
        break;
      case 's':
        // Move the vehicle backward.
        speed--;
        break;
      case 'a':
        // Move the vehicle left.
        direction--;
        break;
      case 'd':
        // Move the vehicle right.
        direction++;
        break;
      case 'q':
        // Stop the vehicle.
        speed = 0;
        direction = 0;
        break;
      case 'x':
        // Exit the program.
        exit(0);
        break;
    }

    // Update the vehicle's position.
    x += speed * cos(direction);
    y += speed * sin(direction);

    // Print the vehicle's position.
    printf("Romeo and Juliet style C Remote control Vehicle Simulation example program\n");
    printf("The vehicle's position is (%d, %d).\n", x, y);
  }

  return 0;
}