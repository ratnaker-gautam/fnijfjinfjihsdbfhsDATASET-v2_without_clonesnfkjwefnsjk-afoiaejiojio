//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAP_SIZE 10

typedef struct {
    int x;
    int y;
    char direction; // N, S, E, W
} Vehicle;

void initializeVehicle(Vehicle *v) {
    v->x = MAP_SIZE / 2; // Start in the middle of the map
    v->y = MAP_SIZE / 2;
    v->direction = 'N'; // Start facing North
}

void printMap(Vehicle *v) {
    printf("Current Map:\n");
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            if (i == v->y && j == v->x) {
                printf("V "); // Vehicle's position
            } else {
                printf(". "); // Empty space
            }
        }
        printf("\n");
    }
}

void moveForward(Vehicle *v) {
    switch (v->direction) {
        case 'N': v->y = (v->y - 1 + MAP_SIZE) % MAP_SIZE; break;
        case 'S': v->y = (v->y + 1) % MAP_SIZE; break;
        case 'E': v->x = (v->x + 1) % MAP_SIZE; break;
        case 'W': v->x = (v->x - 1 + MAP_SIZE) % MAP_SIZE; break;
    }
}

void moveBackward(Vehicle *v) {
    switch (v->direction) {
        case 'N': v->y = (v->y + 1) % MAP_SIZE; break;
        case 'S': v->y = (v->y - 1 + MAP_SIZE) % MAP_SIZE; break;
        case 'E': v->x = (v->x - 1 + MAP_SIZE) % MAP_SIZE; break;
        case 'W': v->x = (v->x + 1) % MAP_SIZE; break;
    }
}

void turnLeft(Vehicle *v) {
    switch (v->direction) {
        case 'N': v->direction = 'W'; break;
        case 'W': v->direction = 'S'; break;
        case 'S': v->direction = 'E'; break;
        case 'E': v->direction = 'N'; break;
    }
}

void turnRight(Vehicle *v) {
    switch (v->direction) {
        case 'N': v->direction = 'E'; break;
        case 'E': v->direction = 'S'; break;
        case 'S': v->direction = 'W'; break;
        case 'W': v->direction = 'N'; break;
    }
}

void displayStatus(Vehicle *v) {
    printf("Vehicle Position: (%d, %d), Facing: %c\n", v->x, v->y, v->direction);
}

int main() {
    Vehicle myVehicle;
    char command[10];

    initializeVehicle(&myVehicle);
    
    printf("Remote Control Vehicle Simulation\n");
    printf("Commands: forward (f), backward (b), left (l), right (r), status (s), exit (e)\n");

    while (1) {
        printMap(&myVehicle);
        displayStatus(&myVehicle);
        printf("Enter command: ");
        scanf("%s", command);

        if (strcmp(command, "f") == 0) {
            moveForward(&myVehicle);
        } else if (strcmp(command, "b") == 0) {
            moveBackward(&myVehicle);
        } else if (strcmp(command, "l") == 0) {
            turnLeft(&myVehicle);
        } else if (strcmp(command, "r") == 0) {
            turnRight(&myVehicle);
        } else if (strcmp(command, "s") == 0) {
            displayStatus(&myVehicle);
        } else if (strcmp(command, "e") == 0) {
            printf("Exiting simulation...\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}