//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define MAX_PASSENGERS 10
#define MAX_WEIGHT 500
#define ELEVATOR_SPEED 5
#define PASSENGER_WAIT_TIME 10

typedef struct {
    int floor;
    int destination;
} Passenger;

void elevator_move(int *current_floor, int destination) {
    int distance = abs(*current_floor - destination);
    int time_to_arrive = distance * PASSENGER_WAIT_TIME / ELEVATOR_SPEED;
    printf("Elevator moving from %d to %d (time to arrive: %d seconds)\n", *current_floor, destination, time_to_arrive);
    sleep(time_to_arrive);
    *current_floor = destination;
}

void passenger_enter(Passenger *passenger) {
    int current_floor = 0;
    int i;
    for (i = 0; i < NUM_FLOORS; i++) {
        if (passenger->floor == i) {
            current_floor = i;
            break;
        }
    }
    printf("Passenger %d enters at floor %d\n", passenger->destination, current_floor);
    elevator_move(&current_floor, passenger->destination);
}

void passenger_exit(Passenger *passenger) {
    printf("Passenger %d exits at floor %d\n", passenger->destination, passenger->floor);
}

int main() {
    srand(time(NULL));
    Passenger passengers[MAX_PASSENGERS];
    int num_passengers = 0;
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].destination = rand() % NUM_FLOORS;
        num_passengers++;
    }
    printf("Simulating elevator with %d passengers...\n", num_passengers);
    int current_floor = 0;
    while (num_passengers > 0) {
        Passenger *next_passenger = NULL;
        for (i = 0; i < num_passengers; i++) {
            if (passengers[i].floor == current_floor && passengers[i].destination > current_floor) {
                next_passenger = &passengers[i];
                break;
            }
        }
        if (next_passenger!= NULL) {
            passenger_enter(next_passenger);
        } else {
            printf("Elevator idle at floor %d\n", current_floor);
        }
        for (i = 0; i < num_passengers; i++) {
            if (passengers[i].floor == current_floor && passengers[i].destination < current_floor) {
                passenger_exit(&passengers[i]);
            }
        }
    }
    return 0;
}