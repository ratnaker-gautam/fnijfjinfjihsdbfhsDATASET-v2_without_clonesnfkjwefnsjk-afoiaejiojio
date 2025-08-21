//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int x;
    int y;
    char direction[10];
} Vehicle;

void initializeVehicle(Vehicle* vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    strcpy(vehicle->direction, "stopped");
}

void moveForward(Vehicle* vehicle) {
    if (strcmp(vehicle->direction, "north") == 0) {
        vehicle->y += 1;
    } else if (strcmp(vehicle->direction, "south") == 0) {
        vehicle->y -= 1;
    } else if (strcmp(vehicle->direction, "east") == 0) {
        vehicle->x += 1;
    } else if (strcmp(vehicle->direction, "west") == 0) {
        vehicle->x -= 1;
    }
}

void moveBackward(Vehicle* vehicle) {
    if (strcmp(vehicle->direction, "north") == 0) {
        vehicle->y -= 1;
    } else if (strcmp(vehicle->direction, "south") == 0) {
        vehicle->y += 1;
    } else if (strcmp(vehicle->direction, "east") == 0) {
        vehicle->x -= 1;
    } else if (strcmp(vehicle->direction, "west") == 0) {
        vehicle->x += 1;
    }
}

void turnLeft(Vehicle* vehicle) {
    if (strcmp(vehicle->direction, "north") == 0) {
        strcpy(vehicle->direction, "west");
    } else if (strcmp(vehicle->direction, "south") == 0) {
        strcpy(vehicle->direction, "east");
    } else if (strcmp(vehicle->direction, "east") == 0) {
        strcpy(vehicle->direction, "north");
    } else if (strcmp(vehicle->direction, "west") == 0) {
        strcpy(vehicle->direction, "south");
    }
}

void turnRight(Vehicle* vehicle) {
    if (strcmp(vehicle->direction, "north") == 0) {
        strcpy(vehicle->direction, "east");
    } else if (strcmp(vehicle->direction, "south") == 0) {
        strcpy(vehicle->direction, "west");
    } else if (strcmp(vehicle->direction, "east") == 0) {
        strcpy(vehicle->direction, "south");
    } else if (strcmp(vehicle->direction, "west") == 0) {
        strcpy(vehicle->direction, "north");
    }
}

void stopVehicle(Vehicle* vehicle) {
    strcpy(vehicle->direction, "stopped");
}

void printStatus(Vehicle* vehicle) {
    printf("Vehicle Position: (%d, %d)\n", vehicle->x, vehicle->y);
    printf("Vehicle Direction: %s\n", vehicle->direction);
}

void displayInstructions() {
    printf("Commands:\n");
    printf("  f - Move Forward\n");
    printf("  b - Move Backward\n");
    printf("  l - Turn Left\n");
    printf("  r - Turn Right\n");
    printf("  s - Stop\n");
    printf("  q - Quit\n");
}

int main() {
    Vehicle vehicle;
    initializeVehicle(&vehicle);
    char command;

    printf("Remote Control Vehicle Simulation\n");
    displayInstructions();

    while (1) {
        printStatus(&vehicle);
        printf("Enter Command: ");
        command = getchar();
        getchar(); // Clear the newline character from buffer

        switch (command) {
            case 'f':
                moveForward(&vehicle);
                break;
            case 'b':
                moveBackward(&vehicle);
                break;
            case 'l':
                turnLeft(&vehicle);
                break;
            case 'r':
                turnRight(&vehicle);
                break;
            case 's':
                stopVehicle(&vehicle);
                break;
            case 'q':
                printf("Exiting simulation...\n");
                exit(0);
            default:
                printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}