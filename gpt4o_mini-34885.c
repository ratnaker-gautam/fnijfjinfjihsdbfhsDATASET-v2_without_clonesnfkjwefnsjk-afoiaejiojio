//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Vehicle;

void print_grid(Vehicle vehicle, int target_x, int target_y) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == vehicle.y && j == vehicle.x) {
                printf("V "); // Vehicle's position
            } else if (i == target_y && j == target_x) {
                printf("T "); // Target's position
            } else {
                printf(". "); // Empty space
            }
        }
        printf("\n");
    }
}

void move_vehicle(Vehicle *vehicle, char direction) {
    switch (direction) {
        case 'w': // Up
            if (vehicle->y > 0) vehicle->y--;
            break;
        case 's': // Down
            if (vehicle->y < GRID_SIZE - 1) vehicle->y++;
            break;
        case 'a': // Left
            if (vehicle->x > 0) vehicle->x--;
            break;
        case 'd': // Right
            if (vehicle->x < GRID_SIZE - 1) vehicle->x++;
            break;
        default:
            printf("Invalid move!\n");
    }
}

int check_target_reached(Vehicle vehicle, int target_x, int target_y) {
    return (vehicle.x == target_x && vehicle.y == target_y);
}

void display_instructions() {
    printf("Remote Control Vehicle Simulation\n");
    printf("Use 'w' to move up, 's' to move down, 'a' to move left, 'd' to move right.\n");
    printf("Type 'q' to quit the simulation.\n");
}

int main() {
    Vehicle vehicle = {0, 0}; // Starting position
    int target_x = GRID_SIZE - 1; // Target position X
    int target_y = GRID_SIZE - 1; // Target position Y
    char command;

    display_instructions();

    while (1) {
        print_grid(vehicle, target_x, target_y);

        if (check_target_reached(vehicle, target_x, target_y)) {
            printf("Congratulations! You've reached the target!\n");
            break;
        }

        printf("Enter command: ");
        command = getchar();
        getchar(); // To consume the newline character

        if (command == 'q') {
            printf("Exiting the simulation. Goodbye!\n");
            break;
        }

        move_vehicle(&vehicle, command);
    }

    return 0;
}