//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define TRUE 1
#define FALSE 0

typedef struct Elevator {
    int current_floor;
    int direction; // 1 for up, -1 for down, 0 for stationary
    int requested_floors[MAX_FLOORS];
} Elevator;

void init_elevator(Elevator *elevator) {
    elevator->current_floor = 0;
    elevator->direction = 0;
    for (int i = 0; i < MAX_FLOORS; i++) {
        elevator->requested_floors[i] = FALSE;
    }
}

void request_floor(Elevator *elevator, int floor) {
    if (floor >= 0 && floor < MAX_FLOORS) {
        elevator->requested_floors[floor] = TRUE;
        printf("Request received for floor %d.\n", floor);
    } else {
        printf("Invalid floor request: %d\n", floor);
    }
}

void move_elevator(Elevator *elevator) {
    if (elevator->direction == 1) {
        if (elevator->current_floor < MAX_FLOORS - 1) {
            printf("Elevator moving up to floor %d...\n", elevator->current_floor + 1);
            elevator->current_floor++;
        } else {
            elevator->direction = 0;
        }
    } else if (elevator->direction == -1) {
        if (elevator->current_floor > 0) {
            printf("Elevator moving down to floor %d...\n", elevator->current_floor - 1);
            elevator->current_floor--;
        } else {
            elevator->direction = 0;
        }
    }
    
    if (elevator->requested_floors[elevator->current_floor]) {
        printf("Elevator has arrived at floor %d.\n", elevator->current_floor);
        elevator->requested_floors[elevator->current_floor] = FALSE;
    }
}

void set_direction(Elevator *elevator) {
    if (elevator->direction == 0) { 
        for (int i = elevator->current_floor + 1; i < MAX_FLOORS; i++) {
            if (elevator->requested_floors[i]) {
                elevator->direction = 1; 
                return;
            }
        }
        for (int i = elevator->current_floor - 1; i >= 0; i--) {
            if (elevator->requested_floors[i]) {
                elevator->direction = -1; 
                return;
            }
        }
    }
}

void elevator_simulation() {
    Elevator elevator;
    init_elevator(&elevator);
    int command;

    while (TRUE) {
        set_direction(&elevator);
        move_elevator(&elevator);
        
        printf("Current Floor: %d | Enter desired floor (0-%d), -1 to exit: ", elevator.current_floor, MAX_FLOORS - 1);
        scanf("%d", &command);

        if (command == -1) {
            printf("Exiting simulation...\n");
            break;
        }
        request_floor(&elevator, command);
        usleep(500000); // simulate delay
    }
}

int main() {
    printf("Welcome to the Elevator Simulation!\n");
    elevator_simulation();
    return 0;
}