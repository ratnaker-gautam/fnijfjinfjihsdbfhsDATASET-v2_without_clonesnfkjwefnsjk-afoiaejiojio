//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1
#define FORWARD 2
#define BACKWARD 3

// Structure to represent the remote control vehicle
typedef struct {
    int direction;
    int speed;
} RemoteControlVehicle;

// Function to initialize the vehicle with default values
RemoteControlVehicle initVehicle(void) {
    RemoteControlVehicle vehicle;
    vehicle.direction = LEFT;
    vehicle.speed = 50;
    return vehicle;
}

// Function to update the vehicle's direction and speed
void updateVehicle(RemoteControlVehicle* vehicle) {
    // Update direction based on user input
    if (getchar() == 'L') {
        vehicle->direction = LEFT;
    } else if (getchar() == 'R') {
        vehicle->direction = RIGHT;
    } else if (getchar() == 'F') {
        vehicle->direction = FORWARD;
    } else if (getchar() == 'B') {
        vehicle->direction = BACKWARD;
    }

    // Update speed based on user input
    if (getchar() == '^') {
        vehicle->speed += 10;
    } else if (getchar() == 'v') {
        vehicle->speed -= 10;
    }

    // Limit speed to a maximum of 100
    if (vehicle->speed > 100) {
        vehicle->speed = 100;
    }
}

// Function to print the vehicle's current state
void printVehicleState(RemoteControlVehicle vehicle) {
    printf("Direction: %s\n", (vehicle.direction == LEFT)? "Left" : (vehicle.direction == RIGHT)? "Right" : "Forward");
    printf("Speed: %d\n", vehicle.speed);
}

int main() {
    // Initialize the vehicle with default values
    RemoteControlVehicle vehicle = initVehicle();

    // Update the vehicle's state based on user input
    while (1) {
        updateVehicle(&vehicle);

        // Print the vehicle's current state
        printf("\nCurrent Vehicle State:\n");
        printVehicleState(vehicle);

        // Wait for the user to press a key
        printf("\nPress any key to continue...");
        getchar();
    }

    return 0;
}