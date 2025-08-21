//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Sherlock's Remote Control Vehicle Simulation

// Vehicle struct
typedef struct {
    int x;
    int y;
    int angle;
} Vehicle;

// Function to move the vehicle forward
void moveForward(Vehicle *vehicle) {
    vehicle->x += 1;
}

// Function to move the vehicle backward
void moveBackward(Vehicle *vehicle) {
    vehicle->x -= 1;
}

// Function to turn the vehicle left
void turnLeft(Vehicle *vehicle) {
    vehicle->angle -= 1;
}

// Function to turn the vehicle right
void turnRight(Vehicle *vehicle) {
    vehicle->angle += 1;
}

// Function to print the vehicle's position and angle
void printVehicle(Vehicle *vehicle) {
    printf("Vehicle position: (%d, %d)\n", vehicle->x, vehicle->y);
    printf("Vehicle angle: %d\n", vehicle->angle);
}

int main() {
    // Create a new vehicle
    Vehicle vehicle = {0, 0, 0};

    // Print the vehicle's initial position and angle
    printVehicle(&vehicle);

    // Move the vehicle forward
    moveForward(&vehicle);

    // Turn the vehicle left
    turnLeft(&vehicle);

    // Move the vehicle backward
    moveBackward(&vehicle);

    // Turn the vehicle right
    turnRight(&vehicle);

    // Print the vehicle's final position and angle
    printVehicle(&vehicle);

    return 0;
}