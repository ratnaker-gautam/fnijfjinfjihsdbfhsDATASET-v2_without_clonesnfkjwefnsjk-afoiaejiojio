//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_FLOORS 10

typedef struct {
    int current_floor;
    bool direction_up; // true means up, false means down
} Elevator;

void initialize_elevator(Elevator *elevator) {
    elevator->current_floor = 0;  // Start at ground floor
    elevator->direction_up = true; // Initial direction is rising
}

void move_elevator(Elevator *elevator) {
    if (elevator->direction_up) {
        if (elevator->current_floor < MAX_FLOORS - 1) {
            elevator->current_floor++;
        } else {
            elevator->direction_up = false;
        }
    } else {
        if (elevator->current_floor > 0) {
            elevator->current_floor--;
        } else {
            elevator->direction_up = true;
        }
    }
}

void print_elevator_status(Elevator elevator) {
    printf("Elevator is at floor %d. Moving %s.\n", 
           elevator.current_floor, 
           elevator.direction_up ? "up" : "down");
}

int main() {
    Elevator elevator;
    initialize_elevator(&elevator);
    
    printf("Welcome to the Elevator Simulation!\n");
    
    for (int i = 0; i < 30; i++) {
        print_elevator_status(elevator);
        move_elevator(&elevator);
        sleep(1); // wait a moment before moving again
    }
    
    printf("Elevator simulation ending.\n");
    return 0;
}