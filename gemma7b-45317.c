//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 5
#define NUM_PASSENGERS 2

typedef struct Passenger {
    char name[20];
    int floor;
    int destination;
} Passenger;

void simulate_elevator(Passenger passengers[]) {

    // Randomly select the floor where the elevator will start and stop
    int start_floor = rand() % NUM_FLOORS;
    int stop_floor = rand() % NUM_FLOORS;

    // If the stop floor is below the start floor, increment the stop floor until it is above the start floor
    if (stop_floor < start_floor) {
        stop_floor++;
    }

    // Print the start and stop floors
    printf("Elevator starts on floor %d and stops on floor %d.\n", start_floor, stop_floor);

    // Simulate the elevator moving to the stop floor
    for (int i = start_floor; i < stop_floor; i++) {
        printf("Elevator is on floor %d.\n", i);
        sleep(1);
    }

    // Print the passengers' destinations
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        printf("%s's destination is floor %d.\n", passengers[i].name, passengers[i].destination);
    }
}

int main() {

    // Create an array of passengers
    Passenger passengers[NUM_PASSENGERS] = {
        {"John Doe", 2, 4},
        {"Jane Doe", 3, 1}
    };

    // Simulate the elevator
    simulate_elevator(passengers);

    return 0;
}