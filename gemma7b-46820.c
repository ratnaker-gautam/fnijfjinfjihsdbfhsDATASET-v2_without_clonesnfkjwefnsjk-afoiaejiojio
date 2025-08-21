//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 5
#define BUTTON_COUNT 4

typedef struct Elevator {
  int currentFloor;
  int destinationFloor;
  int passengers;
  int direction;
  int buttonsPressed;
} Elevator;

Elevator elevator;

void simulateElevator() {
  // Check if the elevator is moving
  if (elevator.direction) {
    // Move the elevator to the destination floor
    elevator.currentFloor++;
    if (elevator.currentFloor == elevator.destinationFloor) {
      // Stop the elevator
      elevator.direction = 0;
      // Open the door
      printf("Door opened on floor %d\n", elevator.currentFloor);
    }
  } else {
    // Check if a button has been pressed
    if (elevator.buttonsPressed) {
      // Set the destination floor
      elevator.destinationFloor = elevator.buttonsPressed;
      // Start the elevator moving
      elevator.direction = 1;
    }
  }
}

void pressButton(int floor) {
  // Check if the button has already been pressed
  if (!elevator.buttonsPressed) {
    // Set the button press
    elevator.buttonsPressed = floor;
  }
}

int main() {
  // Initialize the elevator
  elevator.currentFloor = 1;
  elevator.destinationFloor = 0;
  elevator.passengers = 0;
  elevator.direction = 0;
  elevator.buttonsPressed = 0;

  // Simulate the elevator
  simulateElevator();

  // Press a button
  pressButton(3);

  // Simulate the elevator
  simulateElevator();

  // Press a button
  pressButton(5);

  // Simulate the elevator
  simulateElevator();

  return 0;
}