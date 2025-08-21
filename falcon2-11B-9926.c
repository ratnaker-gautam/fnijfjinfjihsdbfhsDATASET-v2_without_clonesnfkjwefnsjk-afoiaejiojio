//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Define structure for elevator
typedef struct elevator {
    int floor;
    int direction;
    int currentPassenger;
} elevator;

// Function to create elevator object
elevator createElevator(int floor, int direction, int currentPassenger) {
    elevator elevatorObj;
    elevatorObj.floor = floor;
    elevatorObj.direction = direction;
    elevatorObj.currentPassenger = currentPassenger;
    return elevatorObj;
}

// Function to move elevator
void moveElevator(elevator elevatorObj, int newFloor) {
    elevatorObj.floor = newFloor;
    if (elevatorObj.direction == 1) {
        elevatorObj.direction = -1;
    } else {
        elevatorObj.direction = 1;
    }
}

// Function to handle new passenger
void handleNewPassenger(elevator elevatorObj, int newPassenger) {
    if (elevatorObj.currentPassenger == 0 && newPassenger!= 0) {
        elevatorObj.currentPassenger = newPassenger;
    } else {
        printf("Elevator is full. Cannot take new passenger.\n");
    }
}

// Main function
int main() {
    // Create elevator object
    elevator elevatorObj = createElevator(0, 1, 0);

    // Move elevator to 5th floor
    moveElevator(elevatorObj, 5);

    // Handle new passenger
    handleNewPassenger(elevatorObj, 2);

    // Move elevator to 3rd floor
    moveElevator(elevatorObj, 3);

    // Handle new passenger
    handleNewPassenger(elevatorObj, 1);

    // Move elevator to 2nd floor
    moveElevator(elevatorObj, 2);

    // Handle new passenger
    handleNewPassenger(elevatorObj, 3);

    // Move elevator to 1st floor
    moveElevator(elevatorObj, 1);

    // Handle new passenger
    handleNewPassenger(elevatorObj, 0);

    // Move elevator to 0th floor
    moveElevator(elevatorObj, 0);

    // Print final state of elevator
    printf("Final state of elevator:\n");
    printf("Floor: %d\n", elevatorObj.floor);
    printf("Direction: %d\n", elevatorObj.direction);
    printf("Current passenger: %d\n", elevatorObj.currentPassenger);

    return 0;
}