//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: safe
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

// Remote control struct
typedef struct {
    int throttle;
    int steering;
} RemoteControl;

// Function to initialize the vehicle
void initVehicle(Vehicle *vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->speed = 0;
    vehicle->direction = 0;
}

// Function to initialize the remote control
void initRemoteControl(RemoteControl *remote) {
    remote->throttle = 0;
    remote->steering = 0;
}

// Function to update the vehicle's state based on the remote control input
void updateVehicle(Vehicle *vehicle, RemoteControl *remote) {
    // Update the speed
    vehicle->speed += remote->throttle;

    // Update the direction
    vehicle->direction += remote->steering;

    // Update the position
    vehicle->x += vehicle->speed * cos(vehicle->direction);
    vehicle->y += vehicle->speed * sin(vehicle->direction);
}

// Function to print the vehicle's state
void printVehicleState(Vehicle *vehicle) {
    printf("Vehicle state:\n");
    printf("x: %d\n", vehicle->x);
    printf("y: %d\n", vehicle->y);
    printf("speed: %d\n", vehicle->speed);
    printf("direction: %d\n", vehicle->direction);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the vehicle and remote control
    Vehicle vehicle;
    RemoteControl remote;
    initVehicle(&vehicle);
    initRemoteControl(&remote);

    // Simulation loop
    while (1) {
        // Get the remote control input
        remote.throttle = rand() % 10;
        remote.steering = rand() % 10;

        // Update the vehicle's state
        updateVehicle(&vehicle, &remote);

        // Print the vehicle's state
        printVehicleState(&vehicle);
    }

    return 0;
}