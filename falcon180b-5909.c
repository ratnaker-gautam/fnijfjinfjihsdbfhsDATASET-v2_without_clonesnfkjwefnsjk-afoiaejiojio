//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define ELEVATOR_CAPACITY 8
#define MAX_PASSENGERS 20

typedef struct {
    int floor;
    int destination;
    int elevator;
} passenger;

passenger passengers[MAX_PASSENGERS];

void initialize() {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].destination = rand() % NUM_FLOORS;
        passengers[i].elevator = -1;
    }
}

void print_passengers() {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        printf("Passenger %d: Floor %d -> %d, Elevator %d\n", i, passengers[i].floor, passengers[i].destination, passengers[i].elevator);
    }
}

void simulate() {
    int i, j, k, elevator, destination, current_floor, num_passengers;
    time_t start_time, end_time;

    srand(time(NULL));
    initialize();

    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevator = i;
        current_floor = rand() % NUM_FLOORS;
        num_passengers = 0;

        while (num_passengers < ELEVATOR_CAPACITY) {
            destination = passengers[num_passengers].destination;

            if (destination == current_floor) {
                passengers[num_passengers].elevator = elevator;
                num_passengers++;
            } else if (destination > current_floor) {
                current_floor++;
            } else {
                current_floor--;
            }
        }

        printf("Elevator %d: Capacity %d, Passengers: ", elevator, ELEVATOR_CAPACITY);
        for (j = 0; j < num_passengers; j++) {
            printf("%d ", passengers[j].floor);
        }
        printf("\n");

        start_time = time(NULL);
        for (j = 0; j < num_passengers; j++) {
            k = passengers[j].floor;
            while (k!= passengers[j].destination) {
                printf("Elevator %d: Floor %d -> %d\n", elevator, k, k + 1);
                k++;
            }
        }
        end_time = time(NULL);
        printf("Time taken: %ld seconds\n\n", end_time - start_time);
    }
}

int main() {
    simulate();
    return 0;
}