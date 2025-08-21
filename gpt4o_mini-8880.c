//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
    char direction; // N - North, E - East, S - South, W - West
} Vehicle;

void initializeVehicle(Vehicle *v) {
    v->x = GRID_SIZE / 2;
    v->y = GRID_SIZE / 2;
    v->direction = 'N'; // Start facing North
}

void printVehiclePosition(Vehicle *v) {
    printf("Vehicle is at (%d, %d) facing %c\n", v->x, v->y, v->direction);
}

void moveForward(Vehicle *v) {
    switch(v->direction) {
        case 'N': if(v->y > 0) v->y--; break;
        case 'S': if(v->y < GRID_SIZE - 1) v->y++; break;
        case 'E': if(v->x < GRID_SIZE - 1) v->x++; break;
        case 'W': if(v->x > 0) v->x--; break;
    }
}

void moveBackward(Vehicle *v) {
    switch(v->direction) {
        case 'N': if(v->y < GRID_SIZE - 1) v->y++; break;
        case 'S': if(v->y > 0) v->y--; break;
        case 'E': if(v->x > 0) v->x--; break;
        case 'W': if(v->x < GRID_SIZE - 1) v->x++; break;
    }
}

void turnLeft(Vehicle *v) {
    switch(v->direction) {
        case 'N': v->direction = 'W'; break;
        case 'W': v->direction = 'S'; break;
        case 'S': v->direction = 'E'; break;
        case 'E': v->direction = 'N'; break;
    }
}

void turnRight(Vehicle *v) {
    switch(v->direction) {
        case 'N': v->direction = 'E'; break;
        case 'E': v->direction = 'S'; break;
        case 'S': v->direction = 'W'; break;
        case 'W': v->direction = 'N'; break;
    }
}

void displayInstructions() {
    printf("Commands:\n");
    printf("  w - Move Forward\n");
    printf("  s - Move Backward\n");
    printf("  a - Turn Left\n");
    printf("  d - Turn Right\n");
    printf("  q - Quit\n");
}

int main() {
    Vehicle rcVehicle;
    char command;

    initializeVehicle(&rcVehicle);

    displayInstructions();

    while(1) {
        printVehiclePosition(&rcVehicle);
        printf("Enter command: ");
        command = getchar();
        while(getchar() != '\n'); // Clear input buffer
        
        switch(command) {
            case 'w': moveForward(&rcVehicle); break;
            case 's': moveBackward(&rcVehicle); break;
            case 'a': turnLeft(&rcVehicle); break;
            case 'd': turnRight(&rcVehicle); break;
            case 'q': printf("Exiting simulation.\n"); exit(0);
            default: printf("Invalid command! Try again.\n");
        }
    }

    return 0;
}