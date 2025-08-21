//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_VEHICLES 10
#define COMMAND_LENGTH 50
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int x_position;
    int y_position;
    int speed;
} RemoteControlVehicle;

// Function to initialize a vehicle
void initializeVehicle(RemoteControlVehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, NAME_LENGTH);
    vehicle->x_position = 0;
    vehicle->y_position = 0;
    vehicle->speed = 0;
}

// Function to display vehicle status
void displayVehicleStatus(RemoteControlVehicle *vehicle) {
    printf("Vehicle: %s\n", vehicle->name);
    printf("Position: (%d, %d)\n", vehicle->x_position, vehicle->y_position);
    printf("Speed: %d\n", vehicle->speed);
}

// Function to move the vehicle
void moveVehicle(RemoteControlVehicle *vehicle, int dx, int dy) {
    vehicle->x_position += dx;
    vehicle->y_position += dy;
    printf("%s moved to (%d, %d)\n", vehicle->name, vehicle->x_position, vehicle->y_position);
}

// Function to change the vehicle's speed
void changeSpeed(RemoteControlVehicle *vehicle, int speed) {
    vehicle->speed = speed;
    printf("%s speed set to %d\n", vehicle->name, vehicle->speed);
}

// Function to simulate vehicle's operation
void operateVehicle(RemoteControlVehicle *vehicle) {
    char command[COMMAND_LENGTH];

    while (1) {
        printf("Command for %s (move, speed, status, exit): ", vehicle->name);
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0';  // Remove newline

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "status") == 0) {
            displayVehicleStatus(vehicle);
        } else if (strcmp(command, "move") == 0) {
            int dx, dy;
            printf("Enter delta x and delta y: ");
            scanf("%d%d", &dx, &dy);
            getchar();  // Consume newline character
            moveVehicle(vehicle, dx * vehicle->speed, dy * vehicle->speed);
        } else if (strcmp(command, "speed") == 0) {
            int speed;
            printf("Enter new speed: ");
            scanf("%d", &speed);
            getchar();  // Consume newline character
            changeSpeed(vehicle, speed);
        } else {
            printf("Unknown command: %s\n", command);
        }
    }
}

int main() {
    RemoteControlVehicle vehicles[MAX_VEHICLES];
    int vehicleCount = 0;
    char name[NAME_LENGTH];

    printf("Welcome to the Remote Control Vehicle Simulator!\n");

    while (vehicleCount < MAX_VEHICLES) {
        printf("Enter name for vehicle %d (or 'done' to finish): ", vehicleCount + 1);
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';  // Remove newline

        if (strcmp(name, "done") == 0) {
            break;
        }

        initializeVehicle(&vehicles[vehicleCount], name);
        vehicleCount++;
    }

    for (int i = 0; i < vehicleCount; i++) {
        operateVehicle(&vehicles[i]);
    }

    printf("Simulation ended. Thank you for playing!\n");
    return 0;
}