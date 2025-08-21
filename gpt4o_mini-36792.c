//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>

#define MAX_FLOORS 10

typedef struct {
    int current_floor;
    bool going_up;
} Elevator;

void print_status(Elevator *elevator) {
    printf("Elevator is currently on floor %d and is ", elevator->current_floor);
    if (elevator->going_up) {
        printf("going up.\n");
    } else {
        printf("going down.\n");
    }
}

void move_elevator(Elevator *elevator, int target_floor) {
    printf("Moving to floor %d...\n", target_floor);
    while (elevator->current_floor != target_floor) {
        sleep(1); // simulate time taken for the elevator to move
        if (elevator->current_floor < target_floor) {
            elevator->current_floor++;
            elevator->going_up = true;
        } else {
            elevator->current_floor--;
            elevator->going_up = false;
        }
        print_status(elevator);
    }
    printf("Arrived at floor %d.\n", elevator->current_floor);
}

void call_elevator(Elevator *elevator, int requested_floor) {
    printf("Calling elevator to floor %d...\n", requested_floor);
    move_elevator(elevator, requested_floor);
}

void random_request(Elevator *elevator) {
    int requested_floor = rand() % MAX_FLOORS;
    printf("Random request generated for floor %d.\n", requested_floor);
    call_elevator(elevator, requested_floor);
}

int main() {
    Elevator elevator = {0, true}; // Start on floor 0, going up
    srand(time(NULL));
    
    int num_requests = 5;
    printf("Elevator simulation started...\n");

    for (int i = 0; i < num_requests; i++) {
        random_request(&elevator);
        sleep(1); // delay before the next random request
    }

    printf("Simulation finished. Elevator is on floor %d.\n", elevator.current_floor);
    return 0;
}