//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent an elevator
typedef struct {
    int floor;
    int direction;
    int speed;
} elevator;

// Function to initialize an elevator
elevator init_elevator(int floor, int direction, int speed) {
    elevator elevator;
    elevator.floor = floor;
    elevator.direction = direction;
    elevator.speed = speed;
    return elevator;
}

// Function to move the elevator up or down
void move_elevator(elevator elevator, int move) {
    if (move == 1) {
        elevator.floor += elevator.speed;
    } else if (move == -1) {
        elevator.floor -= elevator.speed;
    }
}

// Function to check if the elevator is at the requested floor
int elevator_is_at_floor(elevator elevator, int floor) {
    return elevator.floor == floor;
}

// Function to print the current state of the elevator
void print_elevator(elevator elevator) {
    printf("Current floor: %d\n", elevator.floor);
    printf("Direction: %d\n", elevator.direction);
    printf("Speed: %d\n", elevator.speed);
}

int main() {
    // Initialize the elevator
    elevator elevator = init_elevator(1, 1, 1);

    // Move the elevator up and down
    for (int i = 0; i < 10; i++) {
        move_elevator(elevator, i);
        printf("Moving elevator...\n");
        printf("Current floor: %d\n", elevator.floor);
        printf("Direction: %d\n", elevator.direction);
        printf("Speed: %d\n", elevator.speed);
        printf("\n");
    }

    // Check if the elevator is at the requested floor
    if (elevator_is_at_floor(elevator, 1)) {
        printf("Elevator is at floor 1!\n");
    } else {
        printf("Elevator is not at floor 1.\n");
    }

    // Print the current state of the elevator
    print_elevator(elevator);

    return 0;
}