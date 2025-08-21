//MISTRAL-7B DATASET v1.0 Category: Elevator Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FLOORS 10
#define CAPACITY 5

typedef struct {
    int floor;
    int passengers[CAPACITY];
    int num_passengers;
} Elevator;

void initialize_elevator(Elevator *elevator) {
    elevator->floor = 0;
    elevator->num_passengers = 0;
}

void add_passenger(Elevator *elevator, int floor) {
    if (elevator->num_passengers >= CAPACITY) {
        printf("Elevator is full.\n");
        return;
    }
    elevator->passengers[elevator->num_passengers++] = floor;
}

void move_elevator(Elevator *elevator, int direction) {
    int next_floor = elevator->floor + direction;
    if (next_floor < 0 || next_floor > FLOORS) {
        printf("Out of bounds.\n");
        return;
    }

    printf("Elevator is moving to floor %d.\n", next_floor);
    elevator->floor = next_floor;
}

void simulate_elevator() {
    Elevator elevator;
    int i;
    initialize_elevator(&elevator);

    srand(time(NULL));

    for (i = 0; i < 50; i++) {
        int request = rand() % FLOORS;
        printf("Request from floor %d\n", request);
        add_passenger(&elevator, request);

        int direction = rand() % 2 == 0 ? 1 : -1;
        move_elevator(&elevator, direction);
    }

    printf("Final position: floor %d\n", elevator.floor);
}

int main() {
    simulate_elevator();
    return 0;
}