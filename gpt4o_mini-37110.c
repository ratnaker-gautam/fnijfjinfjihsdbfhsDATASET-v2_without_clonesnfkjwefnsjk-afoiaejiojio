//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 50
#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
    char direction; // 'N', 'E', 'S', 'W'
} Vehicle;

void initialize_vehicle(Vehicle *v) {
    v->x = 0; // Starting position
    v->y = 0; // Starting position
    v->direction = 'N'; // Facing north
}

void print_position(Vehicle *v) {
    printf("Vehicle is at (%d, %d) facing %c\n", v->x, v->y, v->direction);
}

void move_forward(Vehicle *v) {
    switch (v->direction) {
        case 'N': 
            if (v->y < GRID_SIZE - 1) v->y++;
            break;
        case 'E': 
            if (v->x < GRID_SIZE - 1) v->x++;
            break;
        case 'S': 
            if (v->y > 0) v->y--;
            break;
        case 'W': 
            if (v->x > 0) v->x--;
            break;
    }
    print_position(v);
}

void turn_left(Vehicle *v) {
    switch (v->direction) {
        case 'N': v->direction = 'W'; break;
        case 'E': v->direction = 'N'; break;
        case 'S': v->direction = 'E'; break;
        case 'W': v->direction = 'S'; break;
    }
    printf("Turned left, now facing %c\n", v->direction);
}

void turn_right(Vehicle *v) {
    switch (v->direction) {
        case 'N': v->direction = 'E'; break;
        case 'E': v->direction = 'S'; break;
        case 'S': v->direction = 'W'; break;
        case 'W': v->direction = 'N'; break;
    }
    printf("Turned right, now facing %c\n", v->direction);
}

int main() {
    Vehicle myVehicle;
    char command[MAX_COMMAND_LENGTH];

    initialize_vehicle(&myVehicle);

    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    print_position(&myVehicle);

    while (1) {
        printf("Enter command (move, left, right, quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "move") == 0) {
            move_forward(&myVehicle);
        } else if (strcmp(command, "left") == 0) {
            turn_left(&myVehicle);
        } else if (strcmp(command, "right") == 0) {
            turn_right(&myVehicle);
        } else if (strcmp(command, "quit") == 0) {
            printf("Exiting simulation. Final position: ");
            print_position(&myVehicle);
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}