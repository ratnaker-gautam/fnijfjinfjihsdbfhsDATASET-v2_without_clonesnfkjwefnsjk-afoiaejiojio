//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Vehicle;

void initializeVehicle(Vehicle *v) {
    v->x = GRID_SIZE / 2; // Start in the middle of the grid
    v->y = GRID_SIZE / 2;
}

void displayGrid(Vehicle *v) {
    system("clear"); // Clear the terminal

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == v->y && j == v->x) {
                printf("V "); // Vehicle representation
            } else {
                printf(". "); // Empty space
            }
        }
        printf("\n");
    }
    printf("Use WASD to move the vehicle (W=up, A=left, S=down, D=right), Q to quit.\n");
}

void moveVehicle(Vehicle *v, char command) {
    switch (command) {
        case 'w':
            if (v->y > 0) v->y--; // Move up
            break;
        case 's':
            if (v->y < GRID_SIZE - 1) v->y++; // Move down
            break;
        case 'a':
            if (v->x > 0) v->x--; // Move left
            break;
        case 'd':
            if (v->x < GRID_SIZE - 1) v->x++; // Move right
            break;
    }
}

int main() {
    Vehicle vehicle;
    char command;

    initializeVehicle(&vehicle);

    while (1) {
        displayGrid(&vehicle);
        command = getchar();
        getchar(); // Consume the newline character

        if (command == 'q' || command == 'Q') {
            printf("Exiting the simulation.\n");
            break;
        }

        moveVehicle(&vehicle, command);
    }

    return 0;
}