//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Ada Lovelace
// Ada Lovelace-Inspired GPS Navigation Simulation

#include <stdio.h>
#include <stdlib.h>

// Constants representing cardinal directions
#define NORTH 1
#define EAST 2
#define SOUTH 3
#define WEST 4

// Global variables to store the current position and direction
int longitude = 0;
int latitude = 0;
int direction = NORTH;

// Function to simulate moving forward one unit in the current direction
void moveForward() {
  switch (direction) {
    case NORTH:
      latitude++;
      break;
    case EAST:
      longitude++;
      break;
    case SOUTH:
      latitude--;
      break;
    case WEST:
      longitude--;
      break;
  }
}

// Function to simulate turning left
void turnLeft() {
  direction = (direction + 3) % 4 + 1;
}

// Function to simulate turning right
void turnRight() {
  direction = (direction + 1) % 4 + 1;
}

// Function to print the current position and direction
void printPosition() {
  printf("Current position: (%d, %d)\n", longitude, latitude);
  switch (direction) {
    case NORTH:
      printf("Current direction: North\n");
      break;
    case EAST:
      printf("Current direction: East\n");
      break;
    case SOUTH:
      printf("Current direction: South\n");
      break;
    case WEST:
      printf("Current direction: West\n");
      break;
  }
}

int main() {
  // Sample sequence of instructions
  moveForward();
  turnRight();
  moveForward();
  turnLeft();
  moveForward();
  turnRight();
  moveForward();

  // Print the final position and direction
  printPosition();

  return 0;
}