//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    int x;
    int y;
    char direction; // 'N', 'E', 'S', 'W'
} Vehicle;

void initializeVehicle(Vehicle *vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->direction = 'N'; // Start facing North
}

void displayStatus(Vehicle *vehicle) {
    printf("Vehicle is at (%d, %d) facing %c\n", vehicle->x, vehicle->y, vehicle->direction);
}

void moveForward(Vehicle *vehicle) {
    switch (vehicle->direction) {
        case 'N': vehicle->y += 1; break;
        case 'E': vehicle->x += 1; break;
        case 'S': vehicle->y -= 1; break;
        case 'W': vehicle->x -= 1; break;
    }
    printf("Moving forward...\n");
}

void moveBackward(Vehicle *vehicle) {
    switch (vehicle->direction) {
        case 'N': vehicle->y -= 1; break;
        case 'E': vehicle->x -= 1; break;
        case 'S': vehicle->y += 1; break;
        case 'W': vehicle->x += 1; break;
    }
    printf("Moving backward...\n");
}

void turnLeft(Vehicle *vehicle) {
    switch (vehicle->direction) {
        case 'N': vehicle->direction = 'W'; break;
        case 'E': vehicle->direction = 'N'; break;
        case 'S': vehicle->direction = 'E'; break;
        case 'W': vehicle->direction = 'S'; break;
    }
    printf("Turning left...\n");
}

void turnRight(Vehicle *vehicle) {
    switch (vehicle->direction) {
        case 'N': vehicle->direction = 'E'; break;
        case 'E': vehicle->direction = 'S'; break;
        case 'S': vehicle->direction = 'W'; break;
        case 'W': vehicle->direction = 'N'; break;
    }
    printf("Turning right...\n");
}

void executeCommand(Vehicle *vehicle, char *command) {
    if (strcmp(command, "forward") == 0) {
        moveForward(vehicle);
    } else if (strcmp(command, "backward") == 0) {
        moveBackward(vehicle);
    } else if (strcmp(command, "left") == 0) {
        turnLeft(vehicle);
    } else if (strcmp(command, "right") == 0) {
        turnRight(vehicle);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    Vehicle vehicle;
    char command[MAX_COMMAND_LENGTH];

    initializeVehicle(&vehicle);
    
    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    printf("Commands: forward, backward, left, right, exit\n");

    while (1) {
        displayStatus(&vehicle);

        printf("Enter command: ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            command[strcspn(command, "\n")] = 0; // Remove newline character
            if (strcmp(command, "exit") == 0) {
                printf("Exiting the simulation...\n");
                break;
            }
            executeCommand(&vehicle, command);
        } else {
            printf("Error reading command.\n");
        }
        
        usleep(500000); // Sleep for half a second
    }

    return 0;
}