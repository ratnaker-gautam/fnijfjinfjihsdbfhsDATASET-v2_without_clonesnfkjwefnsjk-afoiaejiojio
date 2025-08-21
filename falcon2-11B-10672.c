//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent the vehicle
typedef struct {
    int x;
    int y;
    int heading;
} Vehicle;

// Function to move the vehicle based on input
void moveVehicle(Vehicle* v, int input) {
    switch (input) {
        case 1:
            v->x += 1;
            v->y += 0;
            v->heading += 90;
            break;
        case 2:
            v->x += 0;
            v->y += 1;
            v->heading += 0;
            break;
        case 3:
            v->x -= 1;
            v->y += 0;
            v->heading += -90;
            break;
        case 4:
            v->x -= 0;
            v->y -= 1;
            v->heading += 180;
            break;
    }
}

// Function to print the vehicle's current position
void printVehicle(Vehicle* v) {
    printf("(x, y, heading) = (%d, %d, %d)\n", v->x, v->y, v->heading);
}

int main() {
    // Create a new vehicle
    Vehicle v = {0, 0, 0};

    // Move the vehicle 5 times
    for (int i = 0; i < 5; i++) {
        int input = rand() % 5; // Get a random input
        moveVehicle(&v, input); // Move the vehicle
        printf("Input %d: ", input);
        printVehicle(&v); // Print the vehicle's position
        printf("\n");
    }

    return 0;
}