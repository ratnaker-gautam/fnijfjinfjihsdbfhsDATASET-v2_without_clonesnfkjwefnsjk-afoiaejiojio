//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Define the speed of the vehicle
#define SPEED 1

// Define the direction of the vehicle
#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4

// Define the structure of the vehicle
typedef struct {
    int x;
    int y;
    int direction;
    int speed;
} Vehicle;

// Function to initialize the vehicle
void initVehicle(Vehicle* v) {
    v->x = 0;
    v->y = 0;
    v->direction = FORWARD;
    v->speed = SPEED;
}

// Function to move the vehicle
void moveVehicle(Vehicle* v) {
    int newX, newY;
    switch(v->direction) {
        case FORWARD:
            newX = v->x + v->speed;
            newY = v->y;
            break;
        case BACKWARD:
            newX = v->x - v->speed;
            newY = v->y;
            break;
        case LEFT:
            newX = v->x;
            newY = v->y - v->speed;
            break;
        case RIGHT:
            newX = v->x;
            newY = v->y + v->speed;
            break;
    }
    v->x = newX;
    v->y = newY;
}

// Function to turn the vehicle
void turnVehicle(Vehicle* v, int direction) {
    v->direction = direction;
}

// Function to change the speed of the vehicle
void changeSpeed(Vehicle* v, int speed) {
    v->speed = speed;
}

// Function to display the vehicle
void displayVehicle(Vehicle* v) {
    printf("Vehicle: (%d, %d) Direction: %d Speed: %d\n", v->x, v->y, v->direction, v->speed);
}

// Main function
int main() {
    // Initialize the vehicle
    Vehicle vehicle;
    initVehicle(&vehicle);

    // Display the initial state of the vehicle
    printf("Initial state:\n");
    displayVehicle(&vehicle);

    // Move the vehicle forward
    moveVehicle(&vehicle);
    printf("\nMoved forward:\n");
    displayVehicle(&vehicle);

    // Turn the vehicle left
    turnVehicle(&vehicle, LEFT);
    printf("\nTurned left:\n");
    displayVehicle(&vehicle);

    // Move the vehicle backward
    moveVehicle(&vehicle);
    printf("\nMoved backward:\n");
    displayVehicle(&vehicle);

    // Turn the vehicle right
    turnVehicle(&vehicle, RIGHT);
    printf("\nTurned right:\n");
    displayVehicle(&vehicle);

    // Change the speed of the vehicle
    changeSpeed(&vehicle, 2);
    printf("\nChanged speed:\n");
    displayVehicle(&vehicle);

    // Move the vehicle forward with the new speed
    moveVehicle(&vehicle);
    printf("\nMoved forward with new speed:\n");
    displayVehicle(&vehicle);

    return 0;
}