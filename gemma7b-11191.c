//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_FLOORS 5

#define BUTTON_UP 1
#define BUTTON_DOWN 2
#define BUTTON_STOP 3

#define LIGHT_GREEN 1
#define LIGHT_YELLOW 2
#define LIGHT_RED 3

int main() {

  int currentFloor = 1;
  int targetFloor = 0;
  int direction = 0;
  int lightStatus = LIGHT_GREEN;

  // Initialize the elevator state
  printf("Current floor: %d\n", currentFloor);
  printf("Target floor: %d\n", targetFloor);
  printf("Direction: %d\n", direction);
  printf("Light status: %d\n", lightStatus);

  // Simulate the elevator movement
  while (currentFloor != targetFloor) {
    if (direction == BUTTON_UP) {
      currentFloor++;
      lightStatus = LIGHT_YELLOW;
    } else if (direction == BUTTON_DOWN) {
      currentFloor--;
      lightStatus = LIGHT_YELLOW;
    } else {
      lightStatus = LIGHT_GREEN;
    }

    // Update the elevator state
    printf("Current floor: %d\n", currentFloor);
    printf("Target floor: %d\n", targetFloor);
    printf("Direction: %d\n", direction);
    printf("Light status: %d\n", lightStatus);

    // Pause for a while
    sleep(1);
  }

  // Stop the elevator
  currentFloor = targetFloor;
  lightStatus = LIGHT_GREEN;

  // Update the elevator state
  printf("Current floor: %d\n", currentFloor);
  printf("Target floor: %d\n", targetFloor);
  printf("Direction: %d\n", direction);
  printf("Light status: %d\n", lightStatus);

  return 0;
}