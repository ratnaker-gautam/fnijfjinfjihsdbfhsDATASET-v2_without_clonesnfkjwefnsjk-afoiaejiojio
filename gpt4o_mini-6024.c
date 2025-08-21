//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 50

typedef struct {
    int x;
    int y;
    char direction[10];
} RCVehicle;

void initializeVehicle(RCVehicle *vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    strcpy(vehicle->direction, "NORTH");
}

void printStatus(const RCVehicle *vehicle) {
    printf("Vehicle Position: (%d, %d), Facing: %s\n", vehicle->x, vehicle->y, vehicle->direction);
}

void moveForward(RCVehicle *vehicle) {
    if (strcmp(vehicle->direction, "NORTH") == 0) {
        vehicle->y++;
    } else if (strcmp(vehicle->direction, "SOUTH") == 0) {
        vehicle->y--;
    } else if (strcmp(vehicle->direction, "EAST") == 0) {
        vehicle->x++;
    } else if (strcmp(vehicle->direction, "WEST") == 0) {
        vehicle->x--;
    }
}

void moveBackward(RCVehicle *vehicle) {
    if (strcmp(vehicle->direction, "NORTH") == 0) {
        vehicle->y--;
    } else if (strcmp(vehicle->direction, "SOUTH") == 0) {
        vehicle->y++;
    } else if (strcmp(vehicle->direction, "EAST") == 0) {
        vehicle->x--;
    } else if (strcmp(vehicle->direction, "WEST") == 0) {
        vehicle->x++;
    }
}

void turnLeft(RCVehicle *vehicle) {
    if (strcmp(vehicle->direction, "NORTH") == 0) {
        strcpy(vehicle->direction, "WEST");
    } else if (strcmp(vehicle->direction, "WEST") == 0) {
        strcpy(vehicle->direction, "SOUTH");
    } else if (strcmp(vehicle->direction, "SOUTH") == 0) {
        strcpy(vehicle->direction, "EAST");
    } else if (strcmp(vehicle->direction, "EAST") == 0) {
        strcpy(vehicle->direction, "NORTH");
    }
}

void turnRight(RCVehicle *vehicle) {
    if (strcmp(vehicle->direction, "NORTH") == 0) {
        strcpy(vehicle->direction, "EAST");
    } else if (strcmp(vehicle->direction, "EAST") == 0) {
        strcpy(vehicle->direction, "SOUTH");
    } else if (strcmp(vehicle->direction, "SOUTH") == 0) {
        strcpy(vehicle->direction, "WEST");
    } else if (strcmp(vehicle->direction, "WEST") == 0) {
        strcpy(vehicle->direction, "NORTH");
    }
}

int main() {
    RCVehicle vehicle;
    initializeVehicle(&vehicle);
    char command[MAX_COMMAND_LENGTH];

    printf("Welcome to the Remote Control Vehicle Simulator!\n");
    printStatus(&vehicle);

    while (1) {
        printf("Enter command (forward, backward, left, right, status, exit): ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the simulator. Goodbye!\n");
            break;
        } else if (strcmp(command, "forward") == 0) {
            moveForward(&vehicle);
        } else if (strcmp(command, "backward") == 0) {
            moveBackward(&vehicle);
        } else if (strcmp(command, "left") == 0) {
            turnLeft(&vehicle);
        } else if (strcmp(command, "right") == 0) {
            turnRight(&vehicle);
        } else if (strcmp(command, "status") == 0) {
            printStatus(&vehicle);
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}