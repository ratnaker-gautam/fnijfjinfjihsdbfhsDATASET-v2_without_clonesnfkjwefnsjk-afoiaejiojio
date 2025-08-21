//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 5
#define MAX_PASSENGERS 10

typedef struct Passenger {
    char name[20];
    int floor;
    int destination;
} Passenger;

void simulate_elevator(Passenger passengers[]) {
    int current_floor = 1;
    int destination_floor;
    int num_passengers = 0;

    // Randomly assign destinations for passengers
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].destination = rand() % MAX_FLOORS;
    }

    // Passengers wait for the elevator
    while (num_passengers < MAX_PASSENGERS) {
        printf("Current floor: %d\n", current_floor);
        sleep(1);
        num_passengers++;
    }

    // Elevator moves to each passenger's destination
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        destination_floor = passengers[i].destination;
        while (current_floor != destination_floor) {
            current_floor++;
            printf("Moving to floor: %d\n", current_floor);
            sleep(1);
        }
        printf("Passenger %s has reached their destination.\n", passengers[i].name);
    }

    // Elevator returns to the ground floor
    current_floor = 1;
    printf("Current floor: %d\n", current_floor);
}

int main() {
    Passenger passengers[MAX_PASSENGERS];

    // Simulate the elevator
    simulate_elevator(passengers);

    return 0;
}