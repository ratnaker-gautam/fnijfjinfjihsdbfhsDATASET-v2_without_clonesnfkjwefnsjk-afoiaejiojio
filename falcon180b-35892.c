//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10

// Define elevator structure
typedef struct {
    int curr_floor;
    int dest_floor;
    int direction;
    int waiting_time;
} elevator_t;

// Initialize elevator
void init_elevator(elevator_t *elevator, int curr_floor) {
    elevator->curr_floor = curr_floor;
    elevator->dest_floor = -1;
    elevator->direction = 0;
    elevator->waiting_time = 0;
}

// Move elevator
void move_elevator(elevator_t *elevator, int dest_floor, int direction) {
    elevator->dest_floor = dest_floor;
    elevator->direction = direction;
    elevator->waiting_time = rand() % 5 + 1;
}

// Simulate elevator movement
void simulate_elevator_movement(elevator_t *elevator, int num_people) {
    printf("Elevator is at floor %d and moving towards floor %d\n", elevator->curr_floor, elevator->dest_floor);
    printf("Waiting time: %d seconds\n", elevator->waiting_time);
    sleep(elevator->waiting_time);
    printf("Elevator reached floor %d\n", elevator->dest_floor);
    if (elevator->dest_floor == NUM_FLOORS - 1) {
        printf("All passengers reached their destination\n");
        exit(0);
    }
    if (num_people > 0) {
        printf("Elevator is full. Please wait for the next one.\n");
    } else {
        printf("Elevator is empty. Waiting for passengers...\n");
    }
}

// Simulate passenger arrival
void simulate_passenger_arrival(int num_people) {
    int floor;
    printf("Passenger(s) arrived at floor %d\n", floor);
    if (num_people > 0) {
        printf("Number of passengers: %d\n", num_people);
    }
}

// Main function
int main() {
    srand(time(NULL));
    elevator_t elevator;
    init_elevator(&elevator, 0);
    int num_people = 0;

    while (1) {
        if (num_people == 0) {
            simulate_passenger_arrival(num_people);
        }
        if (num_people > 0 && elevator.dest_floor == -1) {
            move_elevator(&elevator, rand() % NUM_FLOORS, 1);
        }
        if (num_people > 0 && elevator.dest_floor!= -1) {
            simulate_elevator_movement(&elevator, num_people);
        }
    }

    return 0;
}