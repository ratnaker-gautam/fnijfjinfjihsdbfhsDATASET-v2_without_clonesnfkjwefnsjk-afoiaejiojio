//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Define the number of floors
#define NUM_FLOORS 5

// Define the elevator floor numbers
#define FLOOR_1 1
#define FLOOR_2 2
#define FLOOR_3 3
#define FLOOR_4 4
#define FLOOR_5 5

// Define the elevator direction
#define UP 1
#define DOWN 0

// Define the elevator state
#define IDLE 0
#define MOVING 1
#define DOOR_OPEN 2

// Global variables
int currentFloor = FLOOR_1;
int targetFloor = FLOOR_1;
int elevatorState = IDLE;

void moveElevator() {
  // Calculate the direction of travel
  int direction = (targetFloor - currentFloor) > 0 ? UP : DOWN;

  // Set the elevator state to MOVING
  elevatorState = MOVING;

  // Move the elevator to the target floor
  currentFloor += direction;

  // Set the elevator state to DOOR_OPEN
  elevatorState = DOOR_OPEN;
}

int main() {
  // Simulate the elevator being called
  targetFloor = FLOOR_4;

  // Move the elevator
  moveElevator();

  // Print the current floor
  printf("Current floor: %d", currentFloor);

  return 0;
}