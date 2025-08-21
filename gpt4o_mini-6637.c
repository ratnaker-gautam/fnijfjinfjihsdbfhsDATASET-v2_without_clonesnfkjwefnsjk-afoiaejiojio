//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NAME_LEN 50

typedef enum {
    IDLE,
    MOVING_FORWARD,
    MOVING_BACKWARD,
    TURNING_LEFT,
    TURNING_RIGHT
} State;

typedef struct {
    char name[MAX_NAME_LEN];
    State state;
    int distanceMoved;
    int batteryLife;
} RCVehicle;

void initializeVehicle(RCVehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, MAX_NAME_LEN);
    vehicle->state = IDLE;
    vehicle->distanceMoved = 0;
    vehicle->batteryLife = 100; // Assume battery life starts at 100%
}

void updateVehicleState(RCVehicle *vehicle, State newState, int distance) {
    vehicle->state = newState;
    vehicle->distanceMoved += distance;
    vehicle->batteryLife -= distance / 10; // Decrease battery based on distance moved

    if (vehicle->batteryLife < 0) {
        vehicle->batteryLife = 0;
    }
}

void displayVehicleStatus(RCVehicle vehicle) {
    printf("Vehicle Name: %s\n", vehicle.name);
    printf("Current State: ");
    switch (vehicle.state) {
        case IDLE:
            printf("Idle\n");
            break;
        case MOVING_FORWARD:
            printf("Moving Forward\n");
            break;
        case MOVING_BACKWARD:
            printf("Moving Backward\n");
            break;
        case TURNING_LEFT:
            printf("Turning Left\n");
            break;
        case TURNING_RIGHT:
            printf("Turning Right\n");
            break;
    }
    printf("Distance Moved: %d meters\n", vehicle.distanceMoved);
    printf("Battery Life: %d%%\n", vehicle.batteryLife);
}

void executeCommand(RCVehicle *vehicle, const char *command) {
    int distance = 10; // Assume each command moves vehicle 10 meters
    if (strcmp(command, "w") == 0) {
        updateVehicleState(vehicle, MOVING_FORWARD, distance);
    } else if (strcmp(command, "s") == 0) {
        updateVehicleState(vehicle, MOVING_BACKWARD, distance);
    } else if (strcmp(command, "a") == 0) {
        updateVehicleState(vehicle, TURNING_LEFT, distance);
    } else if (strcmp(command, "d") == 0) {
        updateVehicleState(vehicle, TURNING_RIGHT, distance);
    } else if (strcmp(command, "stop") == 0) {
        updateVehicleState(vehicle, IDLE, 0);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    RCVehicle myVehicle;
    initializeVehicle(&myVehicle, "RC Racer");

    char command[20];

    printf("Welcome to the RC Vehicle Simulator!\n");
    printf("Controls:\n");
    printf("w - Move Forward\n");
    printf("s - Move Backward\n");
    printf("a - Turn Left\n");
    printf("d - Turn Right\n");
    printf("stop - Stop the vehicle\n");
    printf("exit - Exit the simulator\n");

    while (1) {
        displayVehicleStatus(myVehicle);
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the simulator. Goodbye!\n");
            break;
        }
        
        executeCommand(&myVehicle, command);
    }

    return 0;
}