//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    char name[50];
    int x;
    int y;
    char direction[10];
} RemoteControlVehicle;

void initializeVehicle(RemoteControlVehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, sizeof(vehicle->name));
    vehicle->x = 0;
    vehicle->y = 0;
    strncpy(vehicle->direction, "NORTH", sizeof(vehicle->direction));
}

void printVehicleStatus(const RemoteControlVehicle *vehicle) {
    printf("Vehicle Name: %s\n", vehicle->name);
    printf("Current Coordinates: (%d, %d)\n", vehicle->x, vehicle->y);
    printf("Current Direction: %s\n", vehicle->direction);
}

void moveVehicle(RemoteControlVehicle *vehicle, int distance) {
    if (strcmp(vehicle->direction, "NORTH") == 0) {
        vehicle->y += distance;
    } else if (strcmp(vehicle->direction, "SOUTH") == 0) {
        vehicle->y -= distance;
    } else if (strcmp(vehicle->direction, "EAST") == 0) {
        vehicle->x += distance;
    } else if (strcmp(vehicle->direction, "WEST") == 0) {
        vehicle->x -= distance;
    }
}

void turnVehicle(RemoteControlVehicle *vehicle, const char *turnDirection) {
    if (strcmp(turnDirection, "LEFT") == 0) {
        if (strcmp(vehicle->direction, "NORTH") == 0)
            strncpy(vehicle->direction, "WEST", sizeof(vehicle->direction));
        else if (strcmp(vehicle->direction, "WEST") == 0)
            strncpy(vehicle->direction, "SOUTH", sizeof(vehicle->direction));
        else if (strcmp(vehicle->direction, "SOUTH") == 0)
            strncpy(vehicle->direction, "EAST", sizeof(vehicle->direction));
        else if (strcmp(vehicle->direction, "EAST") == 0)
            strncpy(vehicle->direction, "NORTH", sizeof(vehicle->direction));
    } else if (strcmp(turnDirection, "RIGHT") == 0) {
        if (strcmp(vehicle->direction, "NORTH") == 0)
            strncpy(vehicle->direction, "EAST", sizeof(vehicle->direction));
        else if (strcmp(vehicle->direction, "EAST") == 0)
            strncpy(vehicle->direction, "SOUTH", sizeof(vehicle->direction));
        else if (strcmp(vehicle->direction, "SOUTH") == 0)
            strncpy(vehicle->direction, "WEST", sizeof(vehicle->direction));
        else if (strcmp(vehicle->direction, "WEST") == 0)
            strncpy(vehicle->direction, "NORTH", sizeof(vehicle->direction));
    }
}

void displayMenu() {
    printf("Remote Control Vehicle Simulation\n");
    printf("Available Commands:\n");
    printf("  MOVE <distance> - Move forward by the specified distance\n");
    printf("  TURN <LEFT/RIGHT> - Turn the vehicle left or right\n");
    printf("  STATUS - Show the current status of the vehicle\n");
    printf("  EXIT - Exit the simulation\n");
}

int main() {
    RemoteControlVehicle vehicle;
    initializeVehicle(&vehicle, "Rover");

    char command[MAX_COMMAND_LENGTH];
    int distance;

    displayMenu();
    
    while (1) {
        printf("\nEnter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strncmp(command, "MOVE", 4) == 0) {
            if (sscanf(command + 5, "%d", &distance) == 1) {
                moveVehicle(&vehicle, distance);
            } else {
                printf("Invalid MOVE command. Please specify a distance.\n");
            }
        } else if (strncmp(command, "TURN", 4) == 0) {
            if (strstr(command, "LEFT") != NULL) {
                turnVehicle(&vehicle, "LEFT");
            } else if (strstr(command, "RIGHT") != NULL) {
                turnVehicle(&vehicle, "RIGHT");
            } else {
                printf("Invalid TURN command. Use LEFT or RIGHT.\n");
            }
        } else if (strcmp(command, "STATUS") == 0) {
            printVehicleStatus(&vehicle);
        } else if (strcmp(command, "EXIT") == 0) {
            printf("Exiting the simulation.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}