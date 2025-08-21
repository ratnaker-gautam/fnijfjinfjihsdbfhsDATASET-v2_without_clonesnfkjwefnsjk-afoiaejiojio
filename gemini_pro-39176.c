//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Vehicle struct
typedef struct {
    int x;
    int y;
    int direction; // 0: up, 1: right, 2: down, 3: left
} Vehicle;

// Remote control struct
typedef struct {
    int throttle; // -1: reverse, 0: idle, 1: forward
    int steering; // -1: left, 0: straight, 1: right
} RemoteControl;

// Initialize the vehicle
void initVehicle(Vehicle *vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->direction = 0;
}

// Initialize the remote control
void initRemoteControl(RemoteControl *remoteControl) {
    remoteControl->throttle = 0;
    remoteControl->steering = 0;
}

// Update the vehicle's position based on the remote control input
void updateVehicle(Vehicle *vehicle, RemoteControl *remoteControl) {
    // Update the vehicle's speed based on the throttle input
    switch (remoteControl->throttle) {
        case -1: // Reverse
            vehicle->x -= 1;
            break;
        case 1: // Forward
            vehicle->x += 1;
            break;
    }

    // Update the vehicle's direction based on the steering input
    switch (remoteControl->steering) {
        case -1: // Left
            vehicle->direction = (vehicle->direction - 1 + 4) % 4;
            break;
        case 1: // Right
            vehicle->direction = (vehicle->direction + 1 + 4) % 4;
            break;
    }

    // Update the vehicle's position based on its direction
    switch (vehicle->direction) {
        case 0: // Up
            vehicle->y += 1;
            break;
        case 1: // Right
            vehicle->x += 1;
            break;
        case 2: // Down
            vehicle->y -= 1;
            break;
        case 3: // Left
            vehicle->x -= 1;
            break;
    }
}

// Print the vehicle's position
void printVehicle(Vehicle *vehicle) {
    printf("Vehicle position: (%d, %d)\n", vehicle->x, vehicle->y);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the vehicle and remote control
    Vehicle vehicle;
    RemoteControl remoteControl;
    initVehicle(&vehicle);
    initRemoteControl(&remoteControl);

    // Run the simulation for a number of steps
    for (int i = 0; i < 100; i++) {
        // Update the remote control input
        remoteControl.throttle = rand() % 3 - 1;
        remoteControl.steering = rand() % 3 - 1;

        // Update the vehicle's position
        updateVehicle(&vehicle, &remoteControl);

        // Print the vehicle's position
        printVehicle(&vehicle);

        // Sleep for a short period of time to simulate the delay between remote control input and vehicle movement
        usleep(100000);
    }

    return 0;
}