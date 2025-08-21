//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Define the number of floors in the elevator
#define NUM_FLOORS 10

// Define the elevator's current floor
int currentFloor = 1;

// Define the elevator's target floor
int targetFloor = 0;

// Define the elevator's movement direction
char direction = ' ';

// Function to move the elevator up one floor
void moveUp() {
  currentFloor++;
  if (currentFloor == targetFloor) {
    direction = 'S';
  }
}

// Function to move the elevator down one floor
void moveDown() {
  currentFloor--;
  if (currentFloor == targetFloor) {
    direction = 'S';
  }
}

// Function to display the elevator's current floor
void displayCurrentFloor() {
  printf("Current floor: %d\n", currentFloor);
}

// Function to display the elevator's target floor
void displayTargetFloor() {
  printf("Target floor: %d\n", targetFloor);
}

// Function to display the elevator's movement direction
void displayDirection() {
  printf("Direction: %c\n", direction);
}

int main() {
  // Initialize the elevator's current floor and target floor
  currentFloor = 1;
  targetFloor = 5;

  // Start the elevator simulation
  while (currentFloor != targetFloor) {
    // Display the elevator's current floor, target floor, and movement direction
    displayCurrentFloor();
    displayTargetFloor();
    displayDirection();

    // Move the elevator up or down one floor
    if (direction == 'U') {
      moveUp();
    } else if (direction == 'D') {
      moveDown();
    }
  }

  // Display the elevator's final position
  displayCurrentFloor();
  displayTargetFloor();
  displayDirection();

  return 0;
}