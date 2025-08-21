//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct {
    int floor;
    int passengers;
} Elevator;

Elevator elevators[MAX_FLOORS];

int main() {
    int floors[MAX_FLOORS] = {0};
    int passengers[MAX_FLOORS] = {0};
    int total_passengers = 0;

    srand(time(NULL));

    for (int i = 0; i < MAX_FLOORS; i++) {
        elevators[i].floor = rand() % MAX_FLOORS;
        elevators[i].passengers = rand() % MAX_PASSENGERS;
        floors[i] = elevators[i].floor;
        passengers[i] = elevators[i].passengers;
        total_passengers += elevators[i].passengers;
    }

    int current_floor = 0;
    int current_passengers = 0;

    while (total_passengers > 0) {
        int passenger = rand() % total_passengers;
        if (passenger <= current_passengers) {
            current_passengers++;
            if (passenger == 0) {
                current_floor++;
                if (current_floor == MAX_FLOORS) {
                    current_floor = 0;
                }
                printf("Elevator %d: Going to floor %d\n", current_floor, elevators[current_floor].floor);
            }
        } else {
            current_passengers -= passenger;
            int destination = rand() % MAX_FLOORS;
            while (destination == current_floor) {
                destination = rand() % MAX_FLOORS;
            }
            printf("Elevator %d: Going to floor %d\n", current_floor, destination);
            elevators[current_floor].floor = destination;
            elevators[current_floor].passengers = rand() % MAX_PASSENGERS;
            floors[current_floor] = destination;
            passengers[current_floor] = elevators[current_floor].passengers;
            total_passengers -= passenger;
            current_floor = destination;
        }
    }

    return 0;
}