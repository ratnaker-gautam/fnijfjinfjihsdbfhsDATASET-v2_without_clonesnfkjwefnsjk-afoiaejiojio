//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: satisfied
/*
 * Elevator Simulation in C
 *
 * Author: [Your Name]
 * Date:   [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 5

struct elevator {
    int id;
    int floor;
    int direction;
    int passengers;
};

int main() {
    struct elevator elevators[MAX_ELEVATORS];

    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].id = i;
        elevators[i].floor = 0;
        elevators[i].direction = 0;
        elevators[i].passengers = 0;
    }

    int num_floors = 0;
    int num_elevators = 0;
    int num_passengers = 0;

    while (num_floors < MAX_FLOORS && num_elevators < MAX_ELEVATORS && num_passengers < MAX_FLOORS * MAX_ELEVATORS) {
        int floor_to_visit = rand() % MAX_FLOORS;
        int elevator_to_use = rand() % MAX_ELEVATORS;
        int num_passengers_to_pick_up = rand() % MAX_FLOORS;

        elevators[elevator_to_use].floor = floor_to_visit;
        elevators[elevator_to_use].direction = floor_to_visit - elevators[elevator_to_use].floor;
        elevators[elevator_to_use].passengers += num_passengers_to_pick_up;

        num_floors++;
        num_elevators++;
        num_passengers += num_passengers_to_pick_up;
    }

    printf("Simulation complete.\n");
    printf("Number of floors visited: %d\n", num_floors);
    printf("Number of elevators used: %d\n", num_elevators);
    printf("Number of passengers picked up: %d\n", num_passengers);

    return 0;
}