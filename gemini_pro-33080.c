//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the robot's movements
#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4

// Define the robot's sensors
#define FRONT 1
#define BACK 2
#define LEFT_SIDE 3
#define RIGHT_SIDE 4

// Define the robot's states
#define SLEEPING 1
#define WAKING 2
#define MOVING 3
#define EXPLORING 4

// Define the robot's environment
#define WALL 1
#define FLOOR 2
#define OBSTACLE 3

// Define the robot's random movement
#define RANDOM_MOVEMENT 1
#define DIRECTED_MOVEMENT 2

// Define the robot's sleep time
#define SLEEP_TIME 1000

// Define the robot's waking time
#define WAKING_TIME 1000

// Define the robot's moving time
#define MOVING_TIME 1000

// Define the robot's exploring time
#define EXPLORING_TIME 1000

// Initialize the robot's position
int x = 0;
int y = 0;

// Initialize the robot's orientation
int orientation = FORWARD;

// Initialize the robot's state
int state = SLEEPING;

// Initialize the robot's environment
int environment[10][10] = {
  {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL},
  {WALL, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, WALL},
  {WALL, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, WALL},
  {WALL, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, WALL},
  {WALL, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, WALL},
  {WALL, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, WALL},
  {WALL, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, WALL},
  {WALL, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, WALL},
  {WALL, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, WALL},
  {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL}
};

// Initialize the robot's random movement
int random_movement = RANDOM_MOVEMENT;

// Initialize the robot's sleep time
int sleep_time = SLEEP_TIME;

// Initialize the robot's waking time
int waking_time = WAKING_TIME;

// Initialize the robot's moving time
int moving_time = MOVING_TIME;

// Initialize the robot's exploring time
int exploring_time = EXPLORING_TIME;

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Main loop
  while (1) {
    // Check the robot's state
    switch (state) {
      case SLEEPING:
        // Sleep for a period of time
        sleep(sleep_time);

        // Wake up
        state = WAKING;
        break;

      case WAKING:
        // Wake up for a period of time
        sleep(waking_time);

        // Start moving
        state = MOVING;
        break;

      case MOVING:
        // Move for a period of time
        sleep(moving_time);

        // Explore for a period of time
        state = EXPLORING;
        break;

      case EXPLORING:
        // Explore for a period of time
        sleep(exploring_time);

        // Go back to sleep
        state = SLEEPING;
        break;
    }

    // Check the robot's environment
    switch (environment[x][y]) {
      case WALL:
        // Turn around
        orientation = (orientation + 2) % 4 + 1;
        break;

      case FLOOR:
        // Move forward
        switch (orientation) {
          case FORWARD:
            y++;
            break;
          case BACKWARD:
            y--;
            break;
          case LEFT:
            x--;
            break;
          case RIGHT:
            x++;
            break;
        }
        break;

      case OBSTACLE:
        // Stop moving
        state = SLEEPING;
        break;
    }

    // Check the robot's random movement
    switch (random_movement) {
      case RANDOM_MOVEMENT:
        // Move in a random direction
        orientation = rand() % 4 + 1;
        break;

      case DIRECTED_MOVEMENT:
        // Move in a directed direction
        orientation = (orientation + 1) % 4 + 1;
        break;
    }

    // Display the robot's position
    printf("(%d, %d)\n", x, y);
  }

  return 0;
}