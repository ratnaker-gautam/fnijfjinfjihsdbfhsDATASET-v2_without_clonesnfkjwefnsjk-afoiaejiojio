//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 20
#define MAX_PASSENGERS 10
#define MAX_DESTINATIONS 100

typedef struct {
    int id;
    int destination;
    int current_floor;
} Passenger;

typedef struct {
    int id;
    int current_floor;
    int destination_floor;
    int direction;
} Elevator;

void init_passengers(Passenger passengers[], int num_passengers) {
    for (int i = 0; i < num_passengers; i++) {
        passengers[i].id = i + 1;
        passengers[i].destination = rand() % MAX_FLOORS + 1;
        passengers[i].current_floor = rand() % MAX_FLOORS + 1;
    }
}

void init_elevators(Elevator elevators[], int num_elevators) {
    for (int i = 0; i < num_elevators; i++) {
        elevators[i].id = i + 1;
        elevators[i].current_floor = rand() % MAX_FLOORS + 1;
        elevators[i].destination_floor = 0;
        elevators[i].direction = 1;
    }
}

void print_passenger(Passenger passenger) {
    printf("Passenger %d is on floor %d and wants to go to floor %d\n", passenger.id, passenger.current_floor, passenger.destination);
}

void print_elevator(Elevator elevator) {
    printf("Elevator %d is on floor %d and going to floor %d\n", elevator.id, elevator.current_floor, elevator.destination_floor);
}

int compare_destinations(const void *a, const void *b) {
    return (*(Passenger *)a).destination - (*(Passenger *)b).destination;
}

int compare_current_floors(const void *a, const void *b) {
    return (*(Passenger *)a).current_floor - (*(Passenger *)b).current_floor;
}

void move_elevator(Elevator *elevator) {
    if (elevator->direction == 1) {
        elevator->current_floor++;
        if (elevator->current_floor > elevator->destination_floor) {
            elevator->direction = 0;
        }
    } else {
        elevator->current_floor--;
        if (elevator->current_floor < elevator->destination_floor) {
            elevator->direction = 1;
        }
    }
}

int main() {
    srand(time(NULL));

    Passenger passengers[MAX_PASSENGERS];
    Elevator elevators[MAX_PASSENGERS];

    int num_passengers = 10;
    init_passengers(passengers, num_passengers);

    int num_elevators = 3;
    init_elevators(elevators, num_elevators);

    qsort(passengers, num_passengers, sizeof(Passenger), compare_destinations);

    while (1) {
        for (int i = 0; i < num_elevators; i++) {
            if (elevators[i].destination_floor == 0) {
                elevators[i].destination_floor = passengers[i * num_passengers / num_elevators].destination;
            }
            move_elevator(&elevators[i]);
        }

        for (int i = 0; i < num_passengers; i++) {
            int elevator_id = i * num_elevators / num_passengers;
            if (elevators[elevator_id].current_floor == passengers[i].current_floor && elevators[elevator_id].destination_floor == passengers[i].destination) {
                elevators[elevator_id].destination_floor = 0;
                passengers[i].current_floor = passengers[i].destination;
            }
        }

        usleep(100000);
    }

    return 0;
}