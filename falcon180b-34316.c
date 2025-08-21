//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 100
#define MAX_PASSENGERS 20
#define MAX_WAIT_TIME 10

typedef struct {
    int floor;
    int destination;
    int wait_time;
} passenger;

void init_passengers(passenger passengers[MAX_PASSENGERS]) {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].destination = rand() % NUM_FLOORS;
        passengers[i].wait_time = rand() % MAX_WAIT_TIME;
    }
}

void print_passengers(passenger passengers[MAX_PASSENGERS]) {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        printf("Passenger %d is on floor %d, going to floor %d, and has been waiting for %d seconds.\n", i, passengers[i].floor, passengers[i].destination, passengers[i].wait_time);
    }
}

void move_passengers(passenger passengers[MAX_PASSENGERS]) {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        if (passengers[i].floor == passengers[i].destination) {
            passengers[i].floor = rand() % NUM_FLOORS;
            passengers[i].destination = rand() % NUM_FLOORS;
            passengers[i].wait_time = rand() % MAX_WAIT_TIME;
        } else {
            passengers[i].floor = (passengers[i].floor + passengers[i].destination) / 2;
        }
    }
}

int main() {
    passenger passengers[MAX_PASSENGERS];
    init_passengers(passengers);

    while (1) {
        print_passengers(passengers);
        move_passengers(passengers);
        printf("\n");
        sleep(1);
    }

    return 0;
}