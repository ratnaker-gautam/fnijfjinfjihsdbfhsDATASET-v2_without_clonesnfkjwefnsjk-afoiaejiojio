//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_VEHICLES 10
#define MAX_SPEED 100

typedef struct {
    char name[20];
    int speed;
    int position;
    int isMoving;
} RemoteControlVehicle;

void initializeVehicle(RemoteControlVehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, sizeof(vehicle->name));
    vehicle->speed = 0;
    vehicle->position = 0;
    vehicle->isMoving = 0;
}

void startVehicle(RemoteControlVehicle *vehicle) {
    vehicle->isMoving = 1;
    printf("%s is now moving at %d speed.\n", vehicle->name, vehicle->speed);
}

void stopVehicle(RemoteControlVehicle *vehicle) {
    vehicle->isMoving = 0;
    vehicle->speed = 0;
    printf("%s has stopped.\n", vehicle->name);
}

void setSpeed(RemoteControlVehicle *vehicle, int speed) {
    if (speed < 0 || speed > MAX_SPEED) {
        printf("Invalid speed. Please enter a value between 0 and %d.\n", MAX_SPEED);
        return;
    }
    vehicle->speed = speed;
    printf("%s's speed set to %d.\n", vehicle->name, vehicle->speed);
}

void moveVehicle(RemoteControlVehicle *vehicle) {
    if (vehicle->isMoving) {
        vehicle->position += vehicle->speed;
        printf("%s moved to position %d.\n", vehicle->name, vehicle->position);
    } else {
        printf("%s is not moving.\n", vehicle->name);
    }
}

void printVehicleStatus(const RemoteControlVehicle *vehicle) {
    printf("Vehicle: %s | Speed: %d | Position: %d | Status: %s\n",
           vehicle->name, vehicle->speed, vehicle->position,
           vehicle->isMoving ? "Moving" : "Stopped");
}

void printAllVehiclesStatus(RemoteControlVehicle vehicles[], int count) {
    printf("\n=== Remote Control Vehicles Status ===\n");
    for (int i = 0; i < count; i++) {
        printVehicleStatus(&vehicles[i]);
    }
    printf("======================================\n");
}

int main() {
    RemoteControlVehicle vehicles[MAX_VEHICLES];
    int vehicleCount = 0;
    char command[50];
    int speed;

    // Initialize vehicles
    initializeVehicle(&vehicles[vehicleCount++], "Car");
    initializeVehicle(&vehicles[vehicleCount++], "Truck");
    initializeVehicle(&vehicles[vehicleCount++], "Boat");

    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    printf("Available commands: START <VehicleName>, STOP <VehicleName>, SET <VehicleName> <Speed>, MOVE <VehicleName>, STATUS, EXIT\n");

    while (1) {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        char action[10], vehicleName[20];
        sscanf(command, "%s %s %d", action, vehicleName, &speed);

        if (strcmp(action, "EXIT") == 0) {
            break;
        } else if (strcmp(action, "START") == 0) {
            for (int i = 0; i < vehicleCount; i++) {
                if (strcmp(vehicles[i].name, vehicleName) == 0) {
                    startVehicle(&vehicles[i]);
                }
            }
        } else if (strcmp(action, "STOP") == 0) {
            for (int i = 0; i < vehicleCount; i++) {
                if (strcmp(vehicles[i].name, vehicleName) == 0) {
                    stopVehicle(&vehicles[i]);
                }
            }
        } else if (strcmp(action, "SET") == 0) {
            for (int i = 0; i < vehicleCount; i++) {
                if (strcmp(vehicles[i].name, vehicleName) == 0) {
                    setSpeed(&vehicles[i], speed);
                }
            }
        } else if (strcmp(action, "MOVE") == 0) {
            for (int i = 0; i < vehicleCount; i++) {
                if (strcmp(vehicles[i].name, vehicleName) == 0) {
                    moveVehicle(&vehicles[i]);
                }
            }
        } else if (strcmp(action, "STATUS") == 0) {
            printAllVehiclesStatus(vehicles, vehicleCount);
        } else {
            printf("Unknown command. Please try again.\n");
        }

        // Simulate waiting before the next command
        usleep(1000000);
    }

    printf("Exiting simulation. Goodbye!\n");
    return 0;
}