//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_NUM_ELEVATORS 4
#define MAX_NUM_FLOORS 10

typedef struct Elevator {
  int currentFloor;
  int targetFloor;
  int passengers;
  int status;
} Elevator;

Elevator elevators[MAX_NUM_ELEVATORS];

void simulateElevator(int elevatorNum) {
  // Randomly choose a target floor
  elevators[elevatorNum].targetFloor = rand() % MAX_NUM_FLOORS;

  // Increment passengers
  elevators[elevatorNum].passengers++;

  // Simulate elevator movement
  for (int floor = elevators[elevatorNum].currentFloor; floor != elevators[elevatorNum].targetFloor; floor++) {
    elevators[elevatorNum].currentFloor = floor;
    printf("Elevator %d is on floor %d.\n", elevatorNum, elevators[elevatorNum].currentFloor);
    sleep(1);
  }

  // Drop passengers
  elevators[elevatorNum].passengers--;

  // Update the elevator's current floor
  elevators[elevatorNum].currentFloor = elevators[elevatorNum].targetFloor;

  // Print the elevator's status
  printf("Elevator %d is on floor %d with %d passengers.\n", elevatorNum, elevators[elevatorNum].currentFloor, elevators[elevatorNum].passengers);
}

int main() {
  // Initialize the elevators
  for (int i = 0; i < MAX_NUM_ELEVATORS; i++) {
    elevators[i].currentFloor = 0;
    elevators[i].targetFloor = 0;
    elevators[i].passengers = 0;
    elevators[i].status = 0;
  }

  // Simulate the elevators
  for (int i = 0; i < MAX_NUM_ELEVATORS; i++) {
    simulateElevator(i);
  }

  return 0;
}