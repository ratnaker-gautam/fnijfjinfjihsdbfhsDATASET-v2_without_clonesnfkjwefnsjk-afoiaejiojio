//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char name[50];
    Position position;
} Vehicle;

void initializeVehicle(Vehicle *vehicle, const char *name, int startX, int startY) {
    strncpy(vehicle->name, name, sizeof(vehicle->name));
    vehicle->position.x = startX;
    vehicle->position.y = startY;
}

void displayGrid(const Vehicle *vehicle) {
    system("clear"); // Use "cls" for Windows
    printf("Vehicle: %s\n", vehicle->name);
    printf("Current Position: (%d, %d)\n", vehicle->position.x, vehicle->position.y);
    printf("Grid Size: %dx%d\n", GRID_SIZE, GRID_SIZE);
    
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == vehicle->position.y && j == vehicle->position.x) {
                printf("V ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void moveVehicle(Vehicle *vehicle, char direction) {
    switch (direction) {
        case 'w': // Up
            if (vehicle->position.y > 0) {
                vehicle->position.y--;
            }
            break;
        case 's': // Down
            if (vehicle->position.y < GRID_SIZE - 1) {
                vehicle->position.y++;
            }
            break;
        case 'a': // Left
            if (vehicle->position.x > 0) {
                vehicle->position.x--;
            }
            break;
        case 'd': // Right
            if (vehicle->position.x < GRID_SIZE - 1) {
                vehicle->position.x++;
            }
            break;
        default:
            printf("Invalid direction! Use w/a/s/d to move.\n");
            break;
    }
}

int main() {
    Vehicle myVehicle;
    initializeVehicle(&myVehicle, "RC Car", 5, 5);
    
    char command;
    while (1) {
        displayGrid(&myVehicle);
        printf("Enter command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command);
        
        if (command == 'q') {
            break;
        }
        
        moveVehicle(&myVehicle, command);
    }
    
    printf("Exiting program. Final Position: (%d, %d)\n", myVehicle.position.x, myVehicle.position.y);
    return 0;
}