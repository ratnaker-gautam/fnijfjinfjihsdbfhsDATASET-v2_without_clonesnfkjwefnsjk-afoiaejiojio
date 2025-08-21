//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_PASSENGERS 20
#define MAX_WAIT_TIME 10

typedef struct {
    int floor;
    int destination;
    int wait_time;
} Passenger;

void initialize_passengers(Passenger passengers[NUM_PASSENGERS]) {
    int i;
    for (i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS + 1;
        passengers[i].destination = rand() % NUM_FLOORS + 1;
        passengers[i].wait_time = rand() % MAX_WAIT_TIME + 1;
    }
}

void print_passengers(Passenger passengers[NUM_PASSENGERS]) {
    int i;
    for (i = 0; i < NUM_PASSENGERS; i++) {
        printf("Passenger %d is on floor %d and wants to go to floor %d\n", i+1, passengers[i].floor, passengers[i].destination);
    }
}

int main() {
    Passenger passengers[NUM_PASSENGERS];
    initialize_passengers(passengers);
    print_passengers(passengers);

    int elevator_floor = 1;
    int num_passengers_in_elevator = 0;

    while (1) {
        int i;
        for (i = 0; i < NUM_PASSENGERS; i++) {
            if (passengers[i].floor == elevator_floor) {
                if (num_passengers_in_elevator < 4) {
                    num_passengers_in_elevator++;
                    printf("Passenger %d enters the elevator\n", i+1);
                } else {
                    printf("Elevator is full. Passenger %d waits.\n", i+1);
                }
            } else if (passengers[i].wait_time-- == 0) {
                printf("Passenger %d has been waiting for too long and decides to take the stairs.\n", i+1);
            }
        }

        if (num_passengers_in_elevator == 0) {
            printf("Elevator is empty.\n");
        } else {
            int j;
            for (j = 0; j < num_passengers_in_elevator; j++) {
                int k;
                for (k = 0; k < NUM_PASSENGERS; k++) {
                    if (passengers[k].destination == elevator_floor) {
                        printf("Passenger %d exits the elevator.\n", k+1);
                        passengers[k].floor = elevator_floor;
                    }
                }
            }
            elevator_floor++;
            if (elevator_floor > NUM_FLOORS) {
                elevator_floor = 1;
            }
        }

        printf("\n");
        sleep(1);
    }

    return 0;
}