//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the structure of a remote control vehicle
typedef struct {
    int x; // Current x-coordinate
    int y; // Current y-coordinate
    int speed; // Current speed
    int direction; // Current direction (1 = forward, -1 = backward)
} Vehicle;

// Function to initialize the vehicle
void initVehicle(Vehicle* v) {
    v->x = 0;
    v->y = 0;
    v->speed = 0;
    v->direction = 1;
}

// Function to move the vehicle forward
void moveForward(Vehicle* v) {
    v->x += v->speed;
    if (v->x > 10) {
        v->x = 10;
        v->direction = -1;
    }
}

// Function to move the vehicle backward
void moveBackward(Vehicle* v) {
    v->x -= v->speed;
    if (v->x < 0) {
        v->x = 0;
        v->direction = 1;
    }
}

// Function to turn the vehicle left
void turnLeft(Vehicle* v) {
    v->y -= v->speed;
    if (v->y < 0) {
        v->y = 0;
        v->direction = 1;
    }
}

// Function to turn the vehicle right
void turnRight(Vehicle* v) {
    v->y += v->speed;
    if (v->y > 10) {
        v->y = 10;
        v->direction = -1;
    }
}

// Function to simulate the remote control vehicle
void simulateVehicle(Vehicle* v, int command) {
    switch (command) {
        case 1: // Move forward
            moveForward(v);
            break;
        case 2: // Move backward
            moveBackward(v);
            break;
        case 3: // Turn left
            turnLeft(v);
            break;
        case 4: // Turn right
            turnRight(v);
            break;
    }
}

// Function to print the current position of the vehicle
void printVehiclePosition(Vehicle* v) {
    printf("Vehicle position: (%d, %d)\n", v->x, v->y);
}

// Main function
int main() {
    // Initialize the vehicle
    Vehicle v;
    initVehicle(&v);

    // Simulate the vehicle for 10 seconds
    for (int i = 0; i < 10; i++) {
        int command = rand() % 4; // Randomly choose a command
        simulateVehicle(&v, command);
        printVehiclePosition(&v);
        sleep(1); // Wait for 1 second
    }

    return 0;
}