//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the vehicle's state
typedef enum {
    STOPPED,
    MOVING_FORWARD,
    MOVING_BACKWARD,
    TURNING_LEFT,
    TURNING_RIGHT
} VehicleState;

// Define the remote control commands
typedef enum {
    STOP,
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
} RemoteControlCommand;

// Create a struct to represent the vehicle
typedef struct {
    VehicleState state;
    int speed;
    int direction;
} Vehicle;

// Create a struct to represent the remote control
typedef struct {
    RemoteControlCommand command;
} RemoteControl;

// Function to initialize the vehicle
void init_vehicle(Vehicle *vehicle) {
    vehicle->state = STOPPED;
    vehicle->speed = 0;
    vehicle->direction = 0;
}

// Function to initialize the remote control
void init_remote_control(RemoteControl *remote_control) {
    remote_control->command = STOP;
}

// Function to update the vehicle's state based on the remote control command
void update_vehicle_state(Vehicle *vehicle, RemoteControl *remote_control) {
    switch (remote_control->command) {
        case STOP:
            vehicle->state = STOPPED;
            vehicle->speed = 0;
            break;
        case FORWARD:
            vehicle->state = MOVING_FORWARD;
            vehicle->speed++;
            break;
        case BACKWARD:
            vehicle->state = MOVING_BACKWARD;
            vehicle->speed--;
            break;
        case LEFT:
            vehicle->state = TURNING_LEFT;
            vehicle->direction--;
            break;
        case RIGHT:
            vehicle->state = TURNING_RIGHT;
            vehicle->direction++;
            break;
    }
}

// Function to simulate the vehicle's movement
void simulate_vehicle_movement(Vehicle *vehicle) {
    switch (vehicle->state) {
        case MOVING_FORWARD:
            vehicle->direction += vehicle->speed;
            break;
        case MOVING_BACKWARD:
            vehicle->direction -= vehicle->speed;
            break;
        case TURNING_LEFT:
            vehicle->direction--;
            break;
        case TURNING_RIGHT:
            vehicle->direction++;
            break;
    }
}

// Function to print the vehicle's state
void print_vehicle_state(Vehicle *vehicle) {
    printf("Vehicle state: ");
    switch (vehicle->state) {
        case STOPPED:
            printf("STOPPED");
            break;
        case MOVING_FORWARD:
            printf("MOVING_FORWARD");
            break;
        case MOVING_BACKWARD:
            printf("MOVING_BACKWARD");
            break;
        case TURNING_LEFT:
            printf("TURNING_LEFT");
            break;
        case TURNING_RIGHT:
            printf("TURNING_RIGHT");
            break;
    }
    printf("\n");
    printf("Vehicle speed: %d\n", vehicle->speed);
    printf("Vehicle direction: %d\n", vehicle->direction);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the vehicle and remote control
    Vehicle vehicle;
    RemoteControl remote_control;

    // Initialize the vehicle and remote control
    init_vehicle(&vehicle);
    init_remote_control(&remote_control);

    // Simulate the vehicle's movement
    while (1) {
        // Get a random remote control command
        remote_control.command = rand() % 5;

        // Update the vehicle's state based on the remote control command
        update_vehicle_state(&vehicle, &remote_control);

        // Simulate the vehicle's movement
        simulate_vehicle_movement(&vehicle);

        // Print the vehicle's state
        print_vehicle_state(&vehicle);
    }

    return 0;
}