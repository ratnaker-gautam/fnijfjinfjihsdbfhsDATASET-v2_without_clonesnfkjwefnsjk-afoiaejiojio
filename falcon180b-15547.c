//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Vehicle struct
typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} Vehicle;

// Function to initialize vehicle
void initVehicle(Vehicle* v) {
    v->x = rand() % 20 + 1; // Randomly place vehicle on x-axis
    v->y = rand() % 10 + 1; // Randomly place vehicle on y-axis
    v->speed = 0; // Initially, the vehicle is not moving
    v->direction = 0; // Initially, the vehicle is facing upwards
}

// Function to move vehicle
void moveVehicle(Vehicle* v) {
    int dx = 0;
    int dy = 0;

    if (v->direction == 0) { // If the vehicle is facing upwards
        dy = v->speed; // Move the vehicle upwards
    }
    else if (v->direction == 1) { // If the vehicle is facing downwards
        dy = -v->speed; // Move the vehicle downwards
    }
    else if (v->direction == 2) { // If the vehicle is facing left
        dx = -v->speed; // Move the vehicle left
    }
    else if (v->direction == 3) { // If the vehicle is facing right
        dx = v->speed; // Move the vehicle right
    }

    v->x += dx; // Update x-coordinate
    v->y += dy; // Update y-coordinate
}

// Function to display vehicle
void displayVehicle(Vehicle* v) {
    printf("Vehicle at (%d,%d) facing %d\n", v->x, v->y, v->direction);
}

// Function to change direction of vehicle
void changeDirection(Vehicle* v) {
    v->direction = (v->direction + 1) % 4; // Change direction by 90 degrees
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator with current time

    Vehicle vehicle;
    initVehicle(&vehicle); // Initialize vehicle

    while (1) {
        moveVehicle(&vehicle); // Move the vehicle
        displayVehicle(&vehicle); // Display the vehicle
        changeDirection(&vehicle); // Change direction of the vehicle
    }

    return 0;
}