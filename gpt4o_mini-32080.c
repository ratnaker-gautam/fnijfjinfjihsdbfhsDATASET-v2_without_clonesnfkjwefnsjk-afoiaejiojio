//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    float speed;       // Vehicle speed
    float direction;   // Vehicle direction in degrees
    int isRunning;     // Vehicle state
} Vehicle;

void startVehicle(Vehicle *vehicle) {
    if (!vehicle->isRunning) {
        vehicle->isRunning = 1;
        vehicle->speed = 0.0;
        vehicle->direction = 0.0;
        printf("Vehicle started.\n");
    } else {
        printf("Vehicle is already running.\n");
    }
}

void stopVehicle(Vehicle *vehicle) {
    if (vehicle->isRunning) {
        vehicle->isRunning = 0;
        vehicle->speed = 0.0;
        printf("Vehicle stopped.\n");
    } else {
        printf("Vehicle is already stopped.\n");
    }
}

void accelerate(Vehicle *vehicle, float amount) {
    if (vehicle->isRunning) {
        vehicle->speed += amount;
        if (vehicle->speed < 0) {
            vehicle->speed = 0;
        }
        printf("Accelerating. Current speed: %.2f\n", vehicle->speed);
    } else {
        printf("Start the vehicle first!\n");
    }
}

void turn(Vehicle *vehicle, float angle) {
    if (vehicle->isRunning) {
        vehicle->direction += angle;
        vehicle->direction = fmod(vehicle->direction, 360.0); // Normalize direction
        if (vehicle->direction < 0) {
            vehicle->direction += 360.0; // Keep direction positive
        }
        printf("Turning. Current direction: %.2f degrees\n", vehicle->direction);
    } else {
        printf("Start the vehicle first!\n");
    }
}

void displayStatus(const Vehicle *vehicle) {
    printf("Vehicle Status:\n");
    printf("Running: %s\n", vehicle->isRunning ? "Yes" : "No");
    printf("Speed: %.2f\n", vehicle->speed);
    printf("Direction: %.2f degrees\n", vehicle->direction);
}

int main() {
    Vehicle vehicle = {0.0, 0.0, 0}; // Initialize Vehicle
    char command[50];

    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    printf("Available commands: start, stop, accelerate <amount>, turn <angle>, status, exit\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        strtok(command, "\n"); // Remove newline character

        if (strcmp(command, "start") == 0) {
            startVehicle(&vehicle);
        } else if (strcmp(command, "stop") == 0) {
            stopVehicle(&vehicle);
        } else if (strncmp(command, "accelerate", 11) == 0) {
            float amount = atof(command + 12);
            accelerate(&vehicle, amount);
        } else if (strncmp(command, "turn", 4) == 0) {
            float angle = atof(command + 5);
            turn(&vehicle, angle);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(&vehicle);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting simulation. Goodbye!\n");
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}