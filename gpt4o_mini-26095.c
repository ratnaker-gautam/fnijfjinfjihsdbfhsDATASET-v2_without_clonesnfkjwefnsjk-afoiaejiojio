//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
    char direction; // N - North, S - South, E - East, W - West
} Vehicle;

void initializeVehicle(Vehicle *vehicle) {
    vehicle->x = GRID_SIZE / 2;
    vehicle->y = GRID_SIZE / 2;
    vehicle->direction = 'N'; // Start facing North
}

void displayGrid(Vehicle vehicle) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == vehicle.y && j == vehicle.x) {
                printf("V ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("Vehicle is facing %c\n", vehicle.direction);
    printf("Use w (forward), s (backward), a (left), d (right), q (quit)\n");
}

void moveForward(Vehicle *vehicle) {
    switch (vehicle->direction) {
        case 'N': if (vehicle->y > 0) vehicle->y--; break;
        case 'S': if (vehicle->y < GRID_SIZE - 1) vehicle->y++; break;
        case 'E': if (vehicle->x < GRID_SIZE - 1) vehicle->x++; break;
        case 'W': if (vehicle->x > 0) vehicle->x--; break;
    }
}

void moveBackward(Vehicle *vehicle) {
    switch (vehicle->direction) {
        case 'N': if (vehicle->y < GRID_SIZE - 1) vehicle->y++; break;
        case 'S': if (vehicle->y > 0) vehicle->y--; break;
        case 'E': if (vehicle->x > 0) vehicle->x--; break;
        case 'W': if (vehicle->x < GRID_SIZE - 1) vehicle->x++; break;
    }
}

void turnLeft(Vehicle *vehicle) {
    switch (vehicle->direction) {
        case 'N': vehicle->direction = 'W'; break;
        case 'S': vehicle->direction = 'E'; break;
        case 'E': vehicle->direction = 'N'; break;
        case 'W': vehicle->direction = 'S'; break;
    }
}

void turnRight(Vehicle *vehicle) {
    switch (vehicle->direction) {
        case 'N': vehicle->direction = 'E'; break;
        case 'S': vehicle->direction = 'W'; break;
        case 'E': vehicle->direction = 'S'; break;
        case 'W': vehicle->direction = 'N'; break;
    }
}

int main() {
    Vehicle rcVehicle;
    initializeVehicle(&rcVehicle);
    
    char command;
    
    while (1) {
        displayGrid(rcVehicle);
        command = getchar(); // Get user command
        getchar(); // Consume newline left in the buffer
        
        if (command == 'w') {
            moveForward(&rcVehicle);
        } else if (command == 's') {
            moveBackward(&rcVehicle);
        } else if (command == 'a') {
            turnLeft(&rcVehicle);
        } else if (command == 'd') {
            turnRight(&rcVehicle);
        } else if (command == 'q') {
            printf("Exiting simulation. Goodbye!\n");
            break;
        } else {
            printf("Invalid command! Use w, s, a, d, or q.\n");
        }
        usleep(500000); // Sleep for half a second
    }
    
    return 0;
}