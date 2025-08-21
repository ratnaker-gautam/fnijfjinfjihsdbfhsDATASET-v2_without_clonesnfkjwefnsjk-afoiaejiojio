//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Define the elevator structure
typedef struct elevator {
    int currentFloor;
    int targetFloor;
    int passengers;
    int direction;
} elevator;

// Function to simulate the elevator movement
void simulateElevator(elevator *ele) {
    // Calculate the distance to the target floor
    int distance = abs(ele->currentFloor - ele->targetFloor);

    // Move the elevator in the direction of the target floor
    if (ele->direction == 0) {
        ele->currentFloor++;
    } else if (ele->direction == 1) {
        ele->currentFloor--;
    }

    // Passengers get off at the target floor
    if (ele->currentFloor == ele->targetFloor) {
        ele->passengers--;
    }

    // Check if the elevator is empty
    if (ele->passengers == 0) {
        ele->currentFloor = 1;
        ele->targetFloor = 0;
    }
}

int main() {
    // Create an elevator object
    elevator ele;
    ele.currentFloor = 1;
    ele.targetFloor = 5;
    ele.passengers = 2;
    ele.direction = 0;

    // Simulate the elevator movement
    simulateElevator(&ele);

    // Print the final state of the elevator
    printf("Current floor: %d\n", ele.currentFloor);
    printf("Target floor: %d\n", ele.targetFloor);
    printf("Passengers: %d\n", ele.passengers);

    return 0;
}