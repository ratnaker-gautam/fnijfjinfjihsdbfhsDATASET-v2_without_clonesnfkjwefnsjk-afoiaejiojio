//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define LEFT_ROTATION 1
#define RIGHT_ROTATION 2
#define STRAIGHT 3

#define MIN_ROTATION_TIME 500
#define MAX_ROTATION_TIME 1000

#define MIN_STRAIGHT_TIME 1000
#define MAX_STRAIGHT_TIME 2000

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a variable to store the robot's current heading
  int heading = 0;

  // Create a loop that will run until the user presses Ctrl-C
  while (1) {
    // Get a random movement from the user
    int movement = rand() % 3 + 1;

    // Update the robot's heading based on the movement
    switch (movement) {
      case LEFT_ROTATION:
        heading -= 90;
        break;
      case RIGHT_ROTATION:
        heading += 90;
        break;
      case STRAIGHT:
        break;
    }

    // Send the movement command to the robot
    printf("Movement: %d\n", movement);
    printf("Heading: %d\n", heading);

    // Sleep for a random amount of time to simulate the robot moving
    int time = 0;
    switch (movement) {
      case LEFT_ROTATION:
      case RIGHT_ROTATION:
        time = rand() % (MAX_ROTATION_TIME - MIN_ROTATION_TIME + 1) + MIN_ROTATION_TIME;
        break;
      case STRAIGHT:
        time = rand() % (MAX_STRAIGHT_TIME - MIN_STRAIGHT_TIME + 1) + MIN_STRAIGHT_TIME;
        break;
    }
    usleep(time * 1000);
  }

  return 0;
}