//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define INITIAL_WAIT_TIME 1000

// Structure to represent an elevator
typedef struct {
    int id;
    int current_floor;
    int target_floor;
    int direction; // 1 = up, -1 = down
    int wait_time;
} Elevator;

// Function to initialize an elevator
void init_elevator(Elevator *elevator, int id, int start_floor) {
    elevator->id = id;
    elevator->current_floor = start_floor;
    elevator->target_floor = start_floor;
    elevator->direction = 0;
    elevator->wait_time = INITIAL_WAIT_TIME;
}

// Function to move an elevator
void move_elevator(Elevator *elevator, int target_floor) {
    if (elevator->current_floor == target_floor) {
        return;
    }

    if (elevator->direction == 0) {
        if (target_floor > elevator->current_floor) {
            elevator->direction = 1;
        } else {
            elevator->direction = -1;
        }
    }

    if (elevator->direction == 1) {
        if (elevator->current_floor < target_floor) {
            elevator->current_floor++;
        } else {
            elevator->current_floor = target_floor;
        }
    } else {
        if (elevator->current_floor > target_floor) {
            elevator->current_floor--;
        } else {
            elevator->current_floor = target_floor;
        }
    }

    elevator->target_floor = target_floor;
}

// Function to simulate elevator movement
void simulate_elevator(Elevator *elevator, int num_requests) {
    int i;

    srand(time(NULL));
    for (i = 0; i < num_requests; i++) {
        int target_floor = rand() % NUM_FLOORS;
        move_elevator(elevator, target_floor);
        printf("Elevator %d moving from %d to %d\n", elevator->id, elevator->current_floor, target_floor);

        usleep(elevator->wait_time);
    }
}

int main() {
    Elevator elevators[NUM_ELEVATORS];

    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        init_elevator(&elevators[i], i + 1, rand() % NUM_FLOORS);
    }

    int num_requests = 10;
    int j;
    for (j = 0; j < num_requests; j++) {
        int elevator_id = rand() % NUM_ELEVATORS;
        simulate_elevator(&elevators[elevator_id], 1);
    }

    return 0;
}