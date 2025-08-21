//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 20
#define MAX_PASSENGERS 20

typedef struct {
    int destination;
    int current_floor;
} Passenger;

void initialize_passengers(Passenger passengers[], int num_passengers) {
    for (int i = 0; i < num_passengers; i++) {
        passengers[i].destination = rand() % MAX_FLOORS + 1;
        passengers[i].current_floor = rand() % MAX_FLOORS + 1;
    }
}

void print_passengers(Passenger passengers[], int num_passengers) {
    for (int i = 0; i < num_passengers; i++) {
        printf("Passenger %d has destination %d and is currently on floor %d\n", i+1, passengers[i].destination, passengers[i].current_floor);
    }
}

void update_passenger_positions(Passenger passengers[], int num_passengers, int elevator_position) {
    for (int i = 0; i < num_passengers; i++) {
        if (passengers[i].current_floor == elevator_position) {
            if (passengers[i].destination > elevator_position) {
                passengers[i].current_floor++;
            } else if (passengers[i].destination < elevator_position) {
                passengers[i].current_floor--;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Passenger passengers[MAX_PASSENGERS];
    int num_passengers = rand() % MAX_PASSENGERS + 1;
    initialize_passengers(passengers, num_passengers);
    print_passengers(passengers, num_passengers);
    int elevator_position = rand() % MAX_FLOORS + 1;
    for (int i = 0; i < 10; i++) {
        printf("Elevator is currently on floor %d\n", elevator_position);
        update_passenger_positions(passengers, num_passengers, elevator_position);
        printf("Current positions of passengers:\n");
        print_passengers(passengers, num_passengers);
        elevator_position = rand() % MAX_FLOORS + 1;
    }
    return 0;
}