//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 5

typedef struct {
    int x;
    int y;
} Vehicle;

void print_grid(Vehicle *v) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == v->x && j == v->y) {
                printf(" V ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

void move_vehicle(Vehicle *v, char direction) {
    if (direction == 'W' && v->x > 0) {
        v->x--;
    } else if (direction == 'S' && v->x < GRID_SIZE - 1) {
        v->x++;
    } else if (direction == 'A' && v->y > 0) {
        v->y--;
    } else if (direction == 'D' && v->y < GRID_SIZE - 1) {
        v->y++;
    } else {
        printf("Invalid move!\n");
    }
}

void execute_command(Vehicle *v) {
    char command[10];
    
    printf("Enter your command (W/A/S/D to move, Q to quit): ");
    fgets(command, sizeof(command), stdin);
    command[strcspn(command, "\n")] = 0; // Remove newline

    if (strcmp(command, "Q") == 0) {
        printf("Exiting the simulation.\n");
        return;
    }

    if (strlen(command) == 1) {
        move_vehicle(v, command[0]);
    } else {
        printf("Invalid command. Try again.\n");
    }

    print_grid(v);
    execute_command(v); // Recursion calls itself for the next command.
}

int main() {
    Vehicle vehicle = {0, 0}; // Start position at (0,0)
    
    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    print_grid(&vehicle);
    execute_command(&vehicle);

    return 0;
}