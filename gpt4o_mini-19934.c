//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define UP 1
#define DOWN -1
#define IDLE 0

typedef struct {
    int current_floor;
    int direction; // 1 for up, -1 for down, 0 for idle
    int requests[MAX_FLOORS];
} Elevator;

void initialize_elevator(Elevator *elevator) {
    elevator->current_floor = 0; // Starting at ground floor
    elevator->direction = IDLE;
    for (int i = 0; i < MAX_FLOORS; i++) {
        elevator->requests[i] = 0; // No requests initially
    }
}

void request_elevator(Elevator *elevator, int floor) {
    if (floor >= 0 && floor < MAX_FLOORS) {
        elevator->requests[floor] = 1; // Mark the request
        printf("Elevator requested at floor: %d\n", floor);
    } else {
        printf("Invalid floor request: %d\n", floor);
    }
}

void move_elevator(Elevator *elevator) {
    if (elevator->direction == IDLE) {
        // Determine next direction
        for (int i = 0; i < MAX_FLOORS; i++) {
            if (elevator->requests[i] == 1) {
                elevator->direction = (i > elevator->current_floor) ? UP : DOWN;
                break;
            }
        }
    }

    // Move elevator based on direction
    if (elevator->direction == UP && elevator->current_floor < MAX_FLOORS - 1) {
        elevator->current_floor++;
        printf("Elevator moving up to floor: %d\n", elevator->current_floor);
    } 
    else if (elevator->direction == DOWN && elevator->current_floor > 0) {
        elevator->current_floor--;
        printf("Elevator moving down to floor: %d\n", elevator->current_floor);
    }

    // Check if any requests have been fulfilled
    if (elevator->requests[elevator->current_floor] == 1) {
        printf("Stopping at floor: %d\n", elevator->current_floor);
        elevator->requests[elevator->current_floor] = 0; // Fulfill request
    }

    // If there are no remaining requests, set to IDLE
    elevator->direction = IDLE;
    for (int i = 0; i < MAX_FLOORS; i++) {
        if (elevator->requests[i] == 1) {
            elevator->direction = (i > elevator->current_floor) ? UP : DOWN;
            break;
        }
    }
}

void display_elevator_status(Elevator *elevator) {
    printf("Current floor: %d, Direction: %s\n", elevator->current_floor,
           elevator->direction == UP ? "UP" : (elevator->direction == DOWN ? "DOWN" : "IDLE"));
}

int main() {
    Elevator elevator;
    initialize_elevator(&elevator);

    // Simulation loop
    while (1) {
        int command;
        display_elevator_status(&elevator);
        printf("Enter floor number to request (0-%d) or -1 to exit: ", MAX_FLOORS - 1);
        scanf("%d", &command);

        if (command == -1) {
            printf("Exiting simulation.\n");
            break;
        }

        request_elevator(&elevator, command);
        move_elevator(&elevator);

        usleep(1000000); // Sleep for 1 second for simulation effect
    }

    return 0;
}