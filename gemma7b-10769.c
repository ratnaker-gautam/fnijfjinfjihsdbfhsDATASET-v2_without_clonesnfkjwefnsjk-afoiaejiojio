//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: secure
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
    int num_passengers = 0;

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (passengers[i].name[0] != '\0') {
            num_passengers++;
            if (current_floor != passengers[i].floor) {
                current_floor = passengers[i].floor;
            }
        }
    }

    printf("Current floor: %d\n", current_floor);
    printf("Number of passengers: %d\n", num_passengers);
}

int main() {
    Passenger passengers[MAX_PASSENGERS];

    // Initialize passengers
    passengers[0].name[0] = 'A';
    passengers[0].floor = 3;
    passengers[0].destination = 5;

    passengers[1].name[0] = 'B';
    passengers[1].floor = 5;
    passengers[1].destination = 2;

    passengers[2].name[0] = 'C';
    passengers[2].floor = 2;
    passengers[2].destination = 4;

    simulate_elevator(passengers);

    return 0;
}