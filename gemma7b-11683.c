//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct Passenger {
    char name[20];
    int floor;
    int destination;
} Passenger;

void simulate_elevator(Passenger passengers[]) {
    int current_floor = 1;
    int destination_floor;
    int num_passengers = 0;

    // Randomly select the destination floor for each passenger
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].destination = rand() % MAX_FLOORS + 1;
    }

    // Passengers get on the elevator
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (passengers[i].floor == current_floor) {
            num_passengers++;
            passengers[i].floor = passengers[i].destination;
        }
    }

    // Elevator moves to the destination floor
    while (current_floor != destination_floor) {
        current_floor++;
        printf("The elevator is moving to floor %d.\n", current_floor);
        sleep(1);
    }

    // Passengers leave the elevator
    for (int i = 0; i < num_passengers; i++) {
        if (passengers[i].floor == current_floor) {
            printf("%s has left the elevator.\n", passengers[i].name);
            passengers[i].floor = 0;
        }
    }

    // Elevator returns to the first floor
    current_floor = 1;
    printf("The elevator is returning to the first floor.\n");
    sleep(1);
}

int main() {
    Passenger passengers[MAX_PASSENGERS];

    // Simulate the elevator
    simulate_elevator(passengers);

    return 0;
}