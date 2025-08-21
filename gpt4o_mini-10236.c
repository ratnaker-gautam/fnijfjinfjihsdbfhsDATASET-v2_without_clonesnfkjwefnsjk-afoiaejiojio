//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_VEHICLES 5
#define COMMAND_LENGTH 20

typedef enum {
    STATUS_STOPPED,
    STATUS_MOVING
} VehicleStatus;

typedef struct {
    char name[20];
    VehicleStatus status;
    int position;
} RemoteControlVehicle;

RemoteControlVehicle vehicles[MAX_VEHICLES];
int vehicle_count = 0;

void initializeVehicle(RemoteControlVehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, sizeof(vehicle->name) - 1);
    vehicle->status = STATUS_STOPPED;
    vehicle->position = 0;
}

void startVehicle(RemoteControlVehicle *vehicle) {
    if (vehicle->status == STATUS_STOPPED) {
        vehicle->status = STATUS_MOVING;
        printf("%s is now moving.\n", vehicle->name);
    } else {
        printf("%s is already moving.\n", vehicle->name);
    }
}

void stopVehicle(RemoteControlVehicle *vehicle) {
    if (vehicle->status == STATUS_MOVING) {
        vehicle->status = STATUS_STOPPED;
        printf("%s has stopped.\n", vehicle->name);
    } else {
        printf("%s is already stopped.\n", vehicle->name);
    }
}

void moveVehicle(RemoteControlVehicle *vehicle, int distance) {
    if (vehicle->status == STATUS_MOVING) {
        vehicle->position += distance;
        printf("%s moved %d units. Current position: %d\n", vehicle->name, distance, vehicle->position);
    } else {
        printf("%s is not moving. Please start the vehicle first.\n", vehicle->name);
    }
}

void displayStatus(RemoteControlVehicle *vehicle) {
    const char *status_str = (vehicle->status == STATUS_MOVING) ? "Moving" : "Stopped";
    printf("Vehicle: %s, Status: %s, Position: %d\n", vehicle->name, status_str, vehicle->position);
}

void listAllVehicles() {
    printf("\nList of all vehicles:\n");
    for (int i = 0; i < vehicle_count; i++) {
        displayStatus(&vehicles[i]);
    }
}

int main() {
    char command[COMMAND_LENGTH];
    
    initializeVehicle(&vehicles[vehicle_count++], "Car");
    initializeVehicle(&vehicles[vehicle_count++], "Boat");
    initializeVehicle(&vehicles[vehicle_count++], "Drone");
    
    while (1) {
        printf("\nEnter command: ");
        fgets(command, COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove new line character

        if (strcasecmp(command, "quit") == 0) {
            printf("Exiting the simulation.\n");
            break;
        } else if (strcasecmp(command, "list") == 0) {
            listAllVehicles();
        } else if (strncmp(command, "start", 5) == 0) {
            int index = atoi(&command[6]) - 1;
            if (index >= 0 && index < vehicle_count) {
                startVehicle(&vehicles[index]);
            } else {
                printf("Invalid vehicle index.\n");
            }
        } else if (strncmp(command, "stop", 4) == 0) {
            int index = atoi(&command[5]) - 1;
            if (index >= 0 && index < vehicle_count) {
                stopVehicle(&vehicles[index]);
            } else {
                printf("Invalid vehicle index.\n");
            }
        } else if (strncmp(command, "move", 4) == 0) {
            int index = atoi(&command[5]) - 1;
            int distance = atoi(&command[7]);
            if (index >= 0 && index < vehicle_count) {
                moveVehicle(&vehicles[index], distance);
            } else {
                printf("Invalid vehicle index.\n");
            }
        } else {
            printf("Unknown command. Please enter 'start <index>', 'stop <index>', 'move <index> <distance>', 'list', or 'quit'.\n");
        }
    }

    return 0;
}