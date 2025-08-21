//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_VEHICLES 10
#define MAX_NAME_LENGTH 50

typedef enum {
    IDLE,
    MOVING_FORWARD,
    MOVING_BACKWARD,
    TURNING_LEFT,
    TURNING_RIGHT
} State;

typedef struct {
    char name[MAX_NAME_LENGTH];
    State state;
    int speed; // Speed in km/h
    int position; // Position in meters
} RemoteControlVehicle;

void initializeVehicle(RemoteControlVehicle* vehicle, const char* name) {
    strncpy(vehicle->name, name, MAX_NAME_LENGTH);
    vehicle->state = IDLE;
    vehicle->speed = 0;
    vehicle->position = 0;
}

void printVehicleStatus(RemoteControlVehicle* vehicle) {
    printf("Vehicle: %s\n", vehicle->name);
    printf("State: %d\n", vehicle->state);
    printf("Speed: %d km/h\n", vehicle->speed);
    printf("Position: %d meters\n", vehicle->position);
    printf("-------------------------\n");
}

void updatePosition(RemoteControlVehicle* vehicle) {
    if (vehicle->state == MOVING_FORWARD) {
        vehicle->position += vehicle->speed;
    } else if (vehicle->state == MOVING_BACKWARD) {
        vehicle->position -= vehicle->speed;
    }
}

void setVehicleState(RemoteControlVehicle* vehicle, State newState, int newSpeed) {
    vehicle->state = newState;
    vehicle->speed = newSpeed;
}

void simulateVehicle(RemoteControlVehicle* vehicle) {
    for (int step = 0; step < 10; step++) {
        updatePosition(vehicle);
        printVehicleStatus(vehicle);
        sleep(1);
    }
}

int main() {
    RemoteControlVehicle vehicles[MAX_VEHICLES];
    int numVehicles = 0;
    char command[100];

    printf("Welcome to RCV Simulator!\n");
    printf("Type 'add <vehicle_name>' to add a vehicle.\n");
    printf("Type 'start <vehicle_id>' to start moving a vehicle.\n");
    printf("Type 'stop <vehicle_id>' to stop a vehicle.\n");
    printf("Type 'status <vehicle_id>' to check the status of a vehicle.\n");
    printf("Type 'exit' to quit.\n");
    
    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strncmp(command, "add ", 4) == 0) {
            if (numVehicles >= MAX_VEHICLES) {
                printf("Maximum vehicle limit reached!\n");
                continue;
            }
            initializeVehicle(&vehicles[numVehicles], command + 4);
            numVehicles++;
            printf("Added vehicle: %s\n", command + 4);
        } else if (strncmp(command, "start ", 6) == 0) {
            int vehicleId = atoi(command + 6);
            if (vehicleId < 0 || vehicleId >= numVehicles) {
                printf("Invalid vehicle ID.\n");
                continue;
            }
            setVehicleState(&vehicles[vehicleId], MOVING_FORWARD, 10);
            printf("Starting vehicle %d: %s\n", vehicleId, vehicles[vehicleId].name);
            simulateVehicle(&vehicles[vehicleId]);
            setVehicleState(&vehicles[vehicleId], IDLE, 0);
        } else if (strncmp(command, "stop ", 5) == 0) {
            int vehicleId = atoi(command + 5);
            if (vehicleId < 0 || vehicleId >= numVehicles) {
                printf("Invalid vehicle ID.\n");
                continue;
            }
            setVehicleState(&vehicles[vehicleId], IDLE, 0);
            printf("Stopped vehicle %d: %s\n", vehicleId, vehicles[vehicleId].name);
        } else if (strncmp(command, "status ", 7) == 0) {
            int vehicleId = atoi(command + 7);
            if (vehicleId < 0 || vehicleId >= numVehicles) {
                printf("Invalid vehicle ID.\n");
                continue;
            }
            printVehicleStatus(&vehicles[vehicleId]);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    printf("Exiting RCV Simulator. Goodbye!\n");
    return 0;
}