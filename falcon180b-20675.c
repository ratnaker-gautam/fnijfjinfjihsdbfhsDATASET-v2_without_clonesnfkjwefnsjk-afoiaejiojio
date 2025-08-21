//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10

struct elevator {
    int current_floor;
    int destination_floor;
    int passengers;
    int moving;
};

struct elevator elevators[NUM_ELEVATORS];

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        elevators[i].passengers = 0;
        elevators[i].moving = 0;
    }
}

void request_elevator(int floor, int destination_floor) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (!elevators[i].moving && elevators[i].current_floor == floor) {
            elevators[i].destination_floor = destination_floor;
            elevators[i].passengers += 1;
            elevators[i].moving = 1;
            break;
        }
    }
}

void move_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].moving) {
            if (elevators[i].current_floor == elevators[i].destination_floor) {
                elevators[i].moving = 0;
            } else if (elevators[i].current_floor < elevators[i].destination_floor) {
                elevators[i].current_floor += 1;
            } else {
                elevators[i].current_floor -= 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_elevators();

    int num_people = 0;
    while (num_people < 30) {
        int floor = rand() % NUM_FLOORS;
        int destination_floor = rand() % NUM_FLOORS;
        request_elevator(floor, destination_floor);
        num_people += 1;
    }

    int current_time = 0;
    while (current_time < 500) {
        move_elevators();
        current_time += 1;
    }

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: Current floor %d, destination floor %d, passengers %d\n", i+1, elevators[i].current_floor, elevators[i].destination_floor, elevators[i].passengers);
    }

    return 0;
}