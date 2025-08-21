//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 20
#define MAX_DESTINATIONS 5

typedef struct {
    int floor;
    int destination;
    int direction;
} passenger;

int main() {
    srand(time(0));
    int num_passengers = rand() % MAX_PASSENGERS + 1;
    passenger passengers[num_passengers];

    for (int i = 0; i < num_passengers; i++) {
        passengers[i].floor = rand() % MAX_FLOORS;
        passengers[i].destination = rand() % MAX_FLOORS;
        passengers[i].direction = rand() % 2;
    }

    int current_floor = 0;
    int num_stops = 0;

    while (num_stops < 10) {
        printf("Elevator at floor %d\n", current_floor);
        for (int i = 0; i < num_passengers; i++) {
            if (passengers[i].floor == current_floor && passengers[i].direction == 1) {
                printf("Passenger %d gets on\n", i+1);
            } else if (passengers[i].floor == current_floor && passengers[i].direction == 0) {
                printf("Passenger %d gets off\n", i+1);
            }
        }

        int next_floor = 0;
        int num_requests = 0;

        for (int i = 0; i < num_passengers; i++) {
            if (passengers[i].floor!= current_floor && passengers[i].destination == current_floor) {
                next_floor = passengers[i].floor;
                num_requests++;
            }
        }

        if (num_requests > 0) {
            current_floor = next_floor;
            num_stops++;
        } else {
            current_floor = (current_floor + 1) % MAX_FLOORS;
        }
    }

    return 0;
}