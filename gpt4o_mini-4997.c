//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

void displayGrid(Position pos) {
    system("clear");  // Clear the terminal screen
    for (int i = 0; i < GRID_SIZE; ++i) {
        for (int j = 0; j < GRID_SIZE; ++j) {
            if (i == pos.y && j == pos.x) {
                printf("R "); // R for Remote control vehicle
            } else {
                printf(". "); // . for empty space
            }
        }
        printf("\n");
    }
    printf("Current Position: (%d, %d)\n", pos.x, pos.y);
}

void moveVehicle(Position *pos, char direction) {
    switch (direction) {
        case 'w':
            if (pos->y > 0) pos->y--;
            break;
        case 's':
            if (pos->y < GRID_SIZE - 1) pos->y++;
            break;
        case 'a':
            if (pos->x > 0) pos->x--;
            break;
        case 'd':
            if (pos->x < GRID_SIZE - 1) pos->x++;
            break;
        default:
            printf("Invalid direction! Use 'w' (up), 's' (down), 'a' (left), 'd' (right).\n");
    }
}

int main() {
    Position vehicle = {0, 0}; // Starting position of the vehicle
    char command;

    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    printf("Control the vehicle using 'w', 'a', 's', 'd' for movement.\n");
    printf("Press 'q' to quit.\n");

    while (1) {
        displayGrid(vehicle);
        printf("Enter your command: ");
        command = getchar();
        while (getchar() != '\n'); // Clear the input buffer

        if (command == 'q') {
            printf("Exiting the simulation. Goodbye!\n");
            break;
        } 

        moveVehicle(&vehicle, command);
        printf("\n");
    }

    return 0;
}