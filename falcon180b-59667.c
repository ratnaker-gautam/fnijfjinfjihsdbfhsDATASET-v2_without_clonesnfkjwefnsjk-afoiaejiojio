//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define MAX_PASSENGERS 10
#define MAX_WAIT_TIME 10

typedef struct {
    int floor;
    int destination;
    int wait_time;
} passenger;

void initialize_passengers(passenger *passengers) {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].destination = rand() % NUM_FLOORS;
        passengers[i].wait_time = rand() % MAX_WAIT_TIME;
    }
}

void print_passengers(passenger *passengers) {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        printf("Passenger %d: floor %d, destination %d, wait time %d\n", i, passengers[i].floor, passengers[i].destination, passengers[i].wait_time);
    }
}

void move_passengers(passenger *passengers, int elevator_floor) {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        if (passengers[i].floor == elevator_floor) {
            if (passengers[i].destination > elevator_floor) {
                elevator_floor++;
            } else if (passengers[i].destination < elevator_floor) {
                elevator_floor--;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    passenger passengers[MAX_PASSENGERS];
    initialize_passengers(passengers);
    print_passengers(passengers);

    int elevator_floor = 0;
    while (1) {
        int i;
        for (i = 0; i < MAX_PASSENGERS; i++) {
            if (passengers[i].wait_time == 0) {
                if (passengers[i].floor == elevator_floor) {
                    elevator_floor = passengers[i].destination;
                } else if (passengers[i].floor < elevator_floor && passengers[i].destination > elevator_floor) {
                    elevator_floor = passengers[i].floor;
                } else if (passengers[i].floor > elevator_floor && passengers[i].destination < elevator_floor) {
                    elevator_floor = passengers[i].floor;
                }
            } else {
                passengers[i].wait_time--;
            }
        }
        printf("Elevator at floor %d\n", elevator_floor);
        sleep(1);
    }

    return 0;
}