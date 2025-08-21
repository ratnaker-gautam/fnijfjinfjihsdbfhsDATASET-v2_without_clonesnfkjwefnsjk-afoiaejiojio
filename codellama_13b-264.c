//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct {
    int floor;
    int direction;
} Passenger;

void print_passengers(Passenger* passengers, int num_passengers) {
    for (int i = 0; i < num_passengers; i++) {
        printf("Passenger %d is on floor %d, going %s\n", i, passengers[i].floor, passengers[i].direction == 1 ? "up" : "down");
    }
}

int main() {
    srand(time(NULL));

    Passenger passengers[MAX_PASSENGERS];
    int num_passengers = 0;

    while (1) {
        // Add a new passenger
        if (num_passengers < MAX_PASSENGERS) {
            passengers[num_passengers].floor = rand() % NUM_FLOORS;
            passengers[num_passengers].direction = rand() % 2 == 0 ? 1 : -1;
            num_passengers++;
        }

        // Print the current state of the elevator
        print_passengers(passengers, num_passengers);

        // Simulate the elevator's movement
        for (int i = 0; i < num_passengers; i++) {
            if (passengers[i].direction == 1) {
                passengers[i].floor++;
            } else {
                passengers[i].floor--;
            }
        }

        // Remove passengers who have reached their destination
        for (int i = 0; i < num_passengers; i++) {
            if (passengers[i].floor == 0 || passengers[i].floor == NUM_FLOORS - 1) {
                for (int j = i; j < num_passengers - 1; j++) {
                    passengers[j] = passengers[j + 1];
                }
                num_passengers--;
            }
        }

        // Wait for a random amount of time before the next simulation
        sleep(rand() % 5);
    }

    return 0;
}