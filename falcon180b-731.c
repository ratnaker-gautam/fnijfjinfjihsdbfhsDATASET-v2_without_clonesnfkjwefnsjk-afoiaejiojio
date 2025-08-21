//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUILDING_HEIGHT 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 8
#define MAX_FLOORS 15
#define MAX_REQUESTS 100
#define ELEVATOR_SPEED 2

typedef struct {
    int floor;
    int direction;
} Elevator;

typedef struct {
    int floor;
    int destination;
} Passenger;

Elevator elevators[NUM_ELEVATORS];
Passenger passengers[MAX_PASSENGERS];

void initialize_elevators() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 1;
        elevators[i].direction = 1;
    }
}

void initialize_passengers() {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].floor = rand() % BUILDING_HEIGHT + 1;
        passengers[i].destination = rand() % BUILDING_HEIGHT + 1;
    }
}

void move_elevator(Elevator* elevator, int floor, int direction) {
    if (direction == 1) {
        if (floor > elevator->floor) {
            elevator->floor++;
        }
    } else if (direction == -1) {
        if (floor < elevator->floor) {
            elevator->floor--;
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_elevators();
    initialize_passengers();

    int i, j;
    for (i = 0; i < MAX_REQUESTS; i++) {
        int elevator_id = rand() % NUM_ELEVATORS;
        Elevator* elevator = &elevators[elevator_id];
        int passenger_id = rand() % MAX_PASSENGERS;
        Passenger* passenger = &passengers[passenger_id];

        move_elevator(elevator, passenger->floor, elevator->direction);

        if (elevator->floor == passenger->floor) {
            if (elevator->direction == 1 && passenger->destination > elevator->floor) {
                elevator->direction = -1;
            } else if (elevator->direction == -1 && passenger->destination < elevator->floor) {
                elevator->direction = 1;
            }
        }

        if (elevator->floor == passenger->destination) {
            printf("Passenger %d reached destination floor %d\n", passenger_id + 1, passenger->destination);
        }
    }

    return 0;
}