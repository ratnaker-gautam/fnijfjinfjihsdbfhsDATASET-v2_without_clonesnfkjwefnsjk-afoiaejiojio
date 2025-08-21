//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the car's speed and direction
#define SPEED 10
#define DIRECTION 0

// Define the car's position
int x = 0;
int y = 0;

// Define the car's remote control commands
#define FORWARD 'w'
#define BACKWARD 's'
#define LEFT 'a'
#define RIGHT 'd'
#define STOP 'q'

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a loop that runs until the user quits
  while (1) {
    // Get the user's input
    char command = getchar();

    // Check if the user wants to quit
    if (command == STOP) {
      break;
    }

    // Update the car's position and direction based on the user's input
    switch (command) {
      case FORWARD:
        y += SPEED;
        break;
      case BACKWARD:
        y -= SPEED;
        break;
      case LEFT:
        x -= SPEED;
        break;
      case RIGHT:
        x += SPEED;
        break;
    }

    // Print the car's position to the console
    printf("Car's position: (%d, %d)\n", x, y);

    // Pause for a brief period of time
    sleep(1);
  }

  return 0;
}