//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

// Define the number of floors
#define NUM_FLOORS 5

// Define the elevator floor number
int currentFloor = 1;

// Define the elevator direction (up or down)
char direction = 'u';

// Define the elevator status (moving, stopped)
int status = 0;

// Function to move the elevator up
void moveUp() {
  if (currentFloor < NUM_FLOORS) {
    currentFloor++;
    status = 1;
  }
}

// Function to move the elevator down
void moveDown() {
  if (currentFloor > 1) {
    currentFloor--;
    status = 1;
  }
}

// Function to stop the elevator
void stop() {
  status = 0;
}

// Main loop
int main() {
  // Simulate the elevator moving
  while (status) {
    switch (direction) {
      case 'u':
        moveUp();
        break;
      case 'd':
        moveDown();
        break;
      case 's':
        stop();
        break;
    }

    // Print the current floor
    printf("Current floor: %d\n", currentFloor);

    // Sleep for 2 seconds
    sleep(2);
  }

  // End of simulation
  return 0;
}