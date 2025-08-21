//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define ELEVATOR_IDLE 0
#define ELEVATOR_MOVING_UP 1
#define ELEVATOR_MOVING_DOWN 2

typedef struct {
    int current_floor;
    int direction;
    int requested_floors[MAX_FLOORS];
} Elevator;

void initialize_elevator(Elevator *elevator) {
    elevator->current_floor = 0;
    elevator->direction = ELEVATOR_IDLE;
    for(int i = 0; i < MAX_FLOORS; i++) {
        elevator->requested_floors[i] = 0;
    }
}

void request_floor(Elevator *elevator, int floor) {
    if (floor < 0 || floor >= MAX_FLOORS) {
        printf("Invalid floor requested.\n");
        return;
    }
    elevator->requested_floors[floor] = 1;
    printf("Floor %d requested.\n", floor);
}

void move_elevator(Elevator *elevator) {
    if (elevator->direction == ELEVATOR_IDLE) {
        for(int i = 0; i < MAX_FLOORS; i++) {
            if (elevator->requested_floors[i]) {
                elevator->direction = (i > elevator->current_floor) ? ELEVATOR_MOVING_UP : ELEVATOR_MOVING_DOWN;
                break;
            }
        }
    }

    if (elevator->direction == ELEVATOR_MOVING_UP) {
        elevator->current_floor++;
        if (elevator->current_floor == MAX_FLOORS - 1) {
            elevator->direction = ELEVATOR_MOVING_DOWN;
        }
    } else if (elevator->direction == ELEVATOR_MOVING_DOWN) {
        elevator->current_floor--;
        if (elevator->current_floor == 0) {
            elevator->direction = ELEVATOR_MOVING_UP;
        }
    }

    if (elevator->requested_floors[elevator->current_floor]) {
        printf("Stopping at floor %d.\n", elevator->current_floor);
        elevator->requested_floors[elevator->current_floor] = 0;
    }
}

void display_elevator_status(Elevator *elevator) {
    printf("Current floor: %d\n", elevator->current_floor);
    printf("Elevator direction: ");
    switch (elevator->direction) {
        case ELEVATOR_IDLE:
            printf("Idle\n");
            break;
        case ELEVATOR_MOVING_UP:
            printf("Moving Up\n");
            break;
        case ELEVATOR_MOVING_DOWN:
            printf("Moving Down\n");
            break;
    }
}

void delay(int seconds) {
    sleep(seconds);
}

int main() {
    Elevator elevator;
    initialize_elevator(&elevator);
    
    srand(time(NULL));

    printf("Elevator Simulation Starting...\n");
    while (1) {
        display_elevator_status(&elevator);

        // Randomly request a floor to simulate user requests
        int random_floor = rand() % MAX_FLOORS;
        request_floor(&elevator, random_floor);

        // Move the elevator for 5 iterations to show movement
        for (int i = 0; i < 5; i++) {
            move_elevator(&elevator);
            display_elevator_status(&elevator);
            delay(1);
        }

        // Check if the elevator is idle (no requests remaining)
        int idle = 1;
        for(int i = 0; i < MAX_FLOORS; i++) {
            if (elevator.requested_floors[i]) {
                idle = 0;
                break;
            }
        }
        if (idle) {
            elevator.direction = ELEVATOR_IDLE;
            printf("Elevator is now idle.\n");
            break; // Exit the loop if idle
        }

        // Pause before the next cycle
        delay(2);
    }

    printf("Elevator Simulation Ending...\n");
    return 0;
}