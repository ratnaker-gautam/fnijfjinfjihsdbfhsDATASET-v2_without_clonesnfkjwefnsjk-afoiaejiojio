//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define MAX_PASSENGERS 20
#define MAX_DESTINATIONS 20

typedef struct {
    int floor;
    int destination;
    int num_passengers;
} Passenger;

typedef struct {
    int current_floor;
    int direction;
    int num_passengers;
    Passenger passengers[MAX_PASSENGERS];
} Elevator;

void initialize_elevator(Elevator* elevator) {
    elevator->current_floor = 1;
    elevator->direction = 1;
    elevator->num_passengers = 0;
}

void add_passenger(Elevator* elevator, int floor, int destination) {
    Passenger* passenger = &elevator->passengers[elevator->num_passengers];
    passenger->floor = floor;
    passenger->destination = destination;
    passenger->num_passengers = 1;
    elevator->num_passengers++;
}

int main() {
    srand(time(NULL));

    Elevator elevator;
    initialize_elevator(&elevator);

    int num_passengers = rand() % MAX_PASSENGERS + 1;
    for (int i = 0; i < num_passengers; i++) {
        int floor = rand() % NUM_FLOORS + 1;
        int destination = rand() % NUM_FLOORS + 1;
        add_passenger(&elevator, floor, destination);
    }

    int current_floor = 1;
    int num_stops = 0;

    while (elevator.num_passengers > 0) {
        printf("Elevator at floor %d\n", current_floor);

        if (elevator.direction == 1 && current_floor == elevator.current_floor) {
            int j;
            for (j = 0; j < elevator.num_passengers; j++) {
                if (elevator.passengers[j].floor == current_floor) {
                    break;
                }
            }

            if (j == elevator.num_passengers) {
                current_floor++;
            } else {
                current_floor = elevator.passengers[j].floor;
            }
        } else if (elevator.direction == -1 && current_floor == elevator.current_floor) {
            int j;
            for (j = 0; j < elevator.num_passengers; j++) {
                if (elevator.passengers[j].floor == current_floor) {
                    break;
                }
            }

            if (j == elevator.num_passengers) {
                current_floor--;
            } else {
                current_floor = elevator.passengers[j].floor;
            }
        } else {
            num_stops++;

            if (num_stops == NUM_FLOORS) {
                num_stops = 0;
                elevator.direction = -elevator.direction;
            }
        }
    }

    printf("All passengers have arrived at their destinations.\n");

    return 0;
}