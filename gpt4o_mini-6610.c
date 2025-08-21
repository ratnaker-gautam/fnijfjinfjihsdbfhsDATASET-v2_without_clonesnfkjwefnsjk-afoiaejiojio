//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define FLOOR_WAIT_TIME 2

typedef struct {
    int current_floor;
    bool requests[MAX_FLOORS];
} Elevator;

void initialize_elevator(Elevator *elevator) {
    elevator->current_floor = 0; // Start at ground floor
    for (int i = 0; i < MAX_FLOORS; i++) {
        elevator->requests[i] = false;
    }
}

void request_floor(Elevator *elevator, int floor) {
    if (floor >= 0 && floor < MAX_FLOORS) {
        elevator->requests[floor] = true;
    } else {
        printf("Invalid floor request!\n");
    }
}

void move_elevator(Elevator *elevator) {
    for (int i = 0; i < MAX_FLOORS; i++) {
        if (elevator->requests[i]) {
            while (elevator->current_floor < i) {
                printf("Elevator is moving up to floor %d...\n", elevator->current_floor + 1);
                elevator->current_floor++;
                sleep(FLOOR_WAIT_TIME);
            }
            while (elevator->current_floor > i) {
                printf("Elevator is moving down to floor %d...\n", elevator->current_floor - 1);
                elevator->current_floor--;
                sleep(FLOOR_WAIT_TIME);
            }
            printf("Elevator has arrived at floor %d!\n", elevator->current_floor);
            elevator->requests[i] = false; // Reset the request
        }
    }
}

void display_menu() {
    printf("Welcome to the Elevator Simulation!\n");
    printf("Please select a floor to go to (0-%d), or -1 to exit:\n", MAX_FLOORS - 1);
}

int main() {
    Elevator myElevator;
    initialize_elevator(&myElevator);
    int userInput;

    while (true) {
        display_menu();
        scanf("%d", &userInput);

        if (userInput == -1) {
            printf("Exiting the elevator simulation. Goodbye!\n");
            break;
        }

        request_floor(&myElevator, userInput);
        move_elevator(&myElevator);
    }

    return 0;
}