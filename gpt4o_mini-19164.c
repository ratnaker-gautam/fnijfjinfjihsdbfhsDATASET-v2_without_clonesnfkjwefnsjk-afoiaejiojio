//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 50

// Define possible directions
typedef enum {
    NORTH,
    EAST,
    SOUTH,
    WEST
} Direction;

// Define structure for the vehicle
typedef struct {
    int x;
    int y;
    Direction dir;
} Vehicle;

// Function to initialize a vehicle
void initialize_vehicle(Vehicle *v) {
    v->x = 0;
    v->y = 0;
    v->dir = NORTH;
}

// Function to print the vehicle's current status
void print_status(Vehicle *v) {
    const char *directions[] = {"North", "East", "South", "West"};
    printf("Vehicle Position: (%d, %d), Direction: %s\n", v->x, v->y, directions[v->dir]);
}

// Function to move the vehicle forward
void move_forward(Vehicle *v) {
    switch (v->dir) {
        case NORTH: v->y += 1; break;
        case EAST:  v->x += 1; break;
        case SOUTH: v->y -= 1; break;
        case WEST:  v->x -= 1; break;
    }
    printf("Moved forward\n");
}

// Function to move the vehicle backward
void move_backward(Vehicle *v) {
    switch (v->dir) {
        case NORTH: v->y -= 1; break;
        case EAST:  v->x -= 1; break;
        case SOUTH: v->y += 1; break;
        case WEST:  v->x += 1; break;
    }
    printf("Moved backward\n");
}

// Function to turn the vehicle left
void turn_left(Vehicle *v) {
    v->dir = (v->dir + 3) % 4; // Turn left is equivalent to -1 (mod 4)
    printf("Turned left\n");
}

// Function to turn the vehicle right
void turn_right(Vehicle *v) {
    v->dir = (v->dir + 1) % 4; // Turn right is equivalent to +1 (mod 4)
    printf("Turned right\n");
}

// Main function
int main() {
    Vehicle myVehicle;
    char command[MAX_LENGTH];
    
    initialize_vehicle(&myVehicle);
    
    while (1) {
        print_status(&myVehicle);
        printf("Enter command (forward, backward, left, right, exit): ");
        fgets(command, MAX_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove the newline character from the input

        if (strcmp(command, "forward") == 0) {
            move_forward(&myVehicle);
        } else if (strcmp(command, "backward") == 0) {
            move_backward(&myVehicle);
        } else if (strcmp(command, "left") == 0) {
            turn_left(&myVehicle);
        } else if (strcmp(command, "right") == 0) {
            turn_right(&myVehicle);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the simulation...\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}