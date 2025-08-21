//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define elevator states
#define IDLE 0
#define MOVING_UP 1
#define MOVING_DOWN 2
#define DOOR_OPEN 3
#define DOOR_CLOSED 4

// Define elevator directions
#define UP 1
#define DOWN 2

// Define elevator speed in floors per second
#define SPEED 1

// Define number of floors and elevators
#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

// Define elevator data structure
typedef struct {
    int floor;
    int direction;
    int state;
} Elevator;

// Initialize elevators
Elevator elevators[NUM_ELEVATORS] = {
    {0, DOWN, IDLE},
    {NUM_FLOORS - 1, UP, IDLE}
};

// Initialize requests
int requests[NUM_FLOORS] = {0};

// Function to move elevator
void move_elevator(Elevator* elevator, int target_floor, int direction) {
    int distance = abs(elevator->floor - target_floor);
    int time_to_move = distance / SPEED;

    for (int i = 0; i < time_to_move; i++) {
        if (direction == UP) {
            elevator->floor++;
        } else {
            elevator->floor--;
        }

        if (elevator->floor == target_floor) {
            elevator->state = DOOR_OPEN;
        }
    }

    elevator->state = IDLE;
}

// Function to process elevator requests
void process_requests() {
    for (int i = 0; i < NUM_FLOORS; i++) {
        if (requests[i]!= 0) {
            for (int j = 0; j < NUM_ELEVATORS; j++) {
                if (elevators[j].state == IDLE) {
                    move_elevator(&elevators[j], i, requests[i] > elevators[j].floor? UP : DOWN);
                    break;
                }
            }

            requests[i] = 0;
        }
    }
}

// Function to simulate elevator operation
void elevator_simulation() {
    srand(time(NULL));

    while (1) {
        process_requests();

        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].state == DOOR_OPEN) {
                printf("Elevator %d is at floor %d with doors open.\n", i + 1, elevators[i].floor);
            } else if (elevators[i].state == MOVING_UP) {
                printf("Elevator %d is moving up from floor %d.\n", i + 1, elevators[i].floor);
            } else if (elevators[i].state == MOVING_DOWN) {
                printf("Elevator %d is moving down from floor %d.\n", i + 1, elevators[i].floor);
            } else {
                printf("Elevator %d is idle at floor %d.\n", i + 1, elevators[i].floor);
            }
        }

        sleep(1);
    }
}

// Main function
int main() {
    elevator_simulation();

    return 0;
}