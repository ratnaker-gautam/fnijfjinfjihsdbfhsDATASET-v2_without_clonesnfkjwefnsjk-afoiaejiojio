//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of floors
#define MAX_FLOORS 10

// Define the current floor of the elevator
int currentFloor = 0;

// Define the elevator's destination floor
int destinationFloor = 0;

// Define a structure to represent a floor
struct Floor {
    int floor;
    int passengers;
};

// Define a structure to represent the elevator
struct Elevator {
    int currentFloor;
    int destinationFloor;
    struct Floor floors[MAX_FLOORS];
};

// Initialize the elevator's structure
struct Elevator elevator;

// Function to move the elevator up one floor
void moveUp() {
    // Check if the elevator is already at the top floor
    if (currentFloor == MAX_FLOORS - 1) {
        // Display a message if the elevator is already at the top floor
        printf("Elevator is already at the top floor.\n");
        return;
    }
    
    // Move the elevator up one floor
    currentFloor++;
}

// Function to move the elevator down one floor
void moveDown() {
    // Check if the elevator is already at the bottom floor
    if (currentFloor == 0) {
        // Display a message if the elevator is already at the bottom floor
        printf("Elevator is already at the bottom floor.\n");
        return;
    }
    
    // Move the elevator down one floor
    currentFloor--;
}

// Function to display the current floor of the elevator
void displayCurrentFloor() {
    printf("Current floor: %d\n", currentFloor);
}

// Function to display the elevator's destination floor
void displayDestinationFloor() {
    printf("Destination floor: %d\n", destinationFloor);
}

// Function to add a passenger to the elevator
void addPassenger() {
    // Check if the elevator is already full
    if (elevator.floors[currentFloor].passengers == MAX_FLOORS - 1) {
        // Display a message if the elevator is already full
        printf("Elevator is already full.\n");
        return;
    }
    
    // Increment the number of passengers on the current floor
    elevator.floors[currentFloor].passengers++;
}

// Function to remove a passenger from the elevator
void removePassenger() {
    // Check if the elevator is empty
    if (elevator.floors[currentFloor].passengers == 0) {
        // Display a message if the elevator is empty
        printf("Elevator is empty.\n");
        return;
    }
    
    // Decrement the number of passengers on the current floor
    elevator.floors[currentFloor].passengers--;
}

// Function to update the elevator's destination floor
void updateDestinationFloor() {
    // Check if the destination floor is valid
    if (destinationFloor < 0 || destinationFloor >= MAX_FLOORS) {
        // Display a message if the destination floor is invalid
        printf("Invalid destination floor.\n");
        return;
    }
    
    // Update the elevator's destination floor
    destinationFloor = currentFloor + 1;
}

// Function to move the elevator to the destination floor
void moveToDestination() {
    // Check if the elevator is already at the destination floor
    if (currentFloor == destinationFloor) {
        // Display a message if the elevator is already at the destination floor
        printf("Elevator is already at the destination floor.\n");
        return;
    }
    
    // Move the elevator to the destination floor
    while (currentFloor!= destinationFloor) {
        // Check if the elevator is moving up or down
        if (currentFloor < destinationFloor) {
            moveUp();
        } else {
            moveDown();
        }
    }
}

// Function to run the elevator simulation
void runElevatorSimulation() {
    srand(time(NULL));
    
    // Initialize the elevator's structure
    elevator.currentFloor = 0;
    elevator.destinationFloor = 0;
    
    // Initialize the elevator's floors
    for (int i = 0; i < MAX_FLOORS; i++) {
        elevator.floors[i].floor = i;
        elevator.floors[i].passengers = 0;
    }
    
    // Display the initial state of the elevator
    printf("Initial state of the elevator:\n");
    displayCurrentFloor();
    displayDestinationFloor();
    
    // Add passengers to the elevator
    addPassenger();
    addPassenger();
    addPassenger();
    
    // Update the elevator's destination floor
    updateDestinationFloor();
    
    // Move the elevator to the destination floor
    moveToDestination();
    
    // Display the final state of the elevator
    printf("Final state of the elevator:\n");
    displayCurrentFloor();
    displayDestinationFloor();
}

// Main function
int main() {
    runElevatorSimulation();
    return 0;
}