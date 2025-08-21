//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100

// Define states for the vehicle
typedef enum {
    STOP,
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
} VehicleState;

// Define a structure for the vehicle
typedef struct {
    VehicleState state;
    int x;
    int y;
} RemoteControlVehicle;

// Function prototypes
void initVehicle(RemoteControlVehicle* vehicle);
void printVehicleState(const RemoteControlVehicle* vehicle);
void processCommand(RemoteControlVehicle* vehicle, const char* command);
void moveVehicle(RemoteControlVehicle* vehicle);

int main() {
    RemoteControlVehicle vehicle;
    char command[MAX_COMMAND_LENGTH];

    initVehicle(&vehicle);

    printf("Remote Control Vehicle Simulation\n");
    printf("Commands: 'forward', 'backward', 'left', 'right', 'stop', 'exit'\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting simulation.\n");
            break;
        }

        processCommand(&vehicle, command);
        moveVehicle(&vehicle);
        printVehicleState(&vehicle);
    }

    return 0;
}

void initVehicle(RemoteControlVehicle* vehicle) {
    vehicle->state = STOP;
    vehicle->x = 0;
    vehicle->y = 0;
}

void printVehicleState(const RemoteControlVehicle* vehicle) {
    printf("Vehicle State: ");
    switch (vehicle->state) {
        case STOP:    printf("Stopped\n"); break;
        case FORWARD: printf("Moving Forward\n"); break;
        case BACKWARD: printf("Moving Backward\n"); break;
        case LEFT:    printf("Turning Left\n"); break;
        case RIGHT:   printf("Turning Right\n"); break;
    }
    printf("Current Position: (%d, %d)\n", vehicle->x, vehicle->y);
}

void processCommand(RemoteControlVehicle* vehicle, const char* command) {
    if (strcmp(command, "forward") == 0) {
        vehicle->state = FORWARD;
    } else if (strcmp(command, "backward") == 0) {
        vehicle->state = BACKWARD;
    } else if (strcmp(command, "left") == 0) {
        vehicle->state = LEFT;
    } else if (strcmp(command, "right") == 0) {
        vehicle->state = RIGHT;
    } else if (strcmp(command, "stop") == 0) {
        vehicle->state = STOP;
    } else {
        printf("Unknown command: %s\n", command);
    }
}

void moveVehicle(RemoteControlVehicle* vehicle) {
    switch (vehicle->state) {
        case FORWARD:
            vehicle->y += 1;  // Move forward in Y direction
            break;
        case BACKWARD:
            vehicle->y -= 1;  // Move backward in Y direction
            break;
        case LEFT:
            vehicle->x -= 1;  // Move left in X direction
            break;
        case RIGHT:
            vehicle->x += 1;  // Move right in X direction
            break;
        case STOP:
            // No movement
            break;
    }
}