//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>
#include <sys/types.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10
#define MAX_TIME 5

struct elevator {
    int floor;
    int num_passengers;
    int direction;
    int state;
};

void print_elevator_status(struct elevator elevators[NUM_ELEVATORS]) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: floor %d, %d passengers, direction %s, state %s\n", i, elevators[i].floor, elevators[i].num_passengers, (elevators[i].direction == 1) ? "up" : "down", (elevators[i].state == 1) ? "moving" : "stopped");
    }
}

void move_elevators(struct elevator elevators[NUM_ELEVATORS]) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].state == 1) {
            elevators[i].floor += elevators[i].direction;
            if (elevators[i].floor == 0 || elevators[i].floor == NUM_FLOORS - 1) {
                elevators[i].state = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    struct elevator elevators[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 1;
        elevators[i].num_passengers = 0;
        elevators[i].direction = 1;
        elevators[i].state = 0;
    }

    int num_passengers = 0;
    while (num_passengers < MAX_PASSENGERS) {
        int floor = rand() % NUM_FLOORS;
        int direction = rand() % 2;

        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].floor == floor && elevators[i].direction == direction) {
                elevators[i].num_passengers++;
                break;
            }
        }

        num_passengers++;
        sleep(1);
    }

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].state = 1;
    }

    for (int i = 0; i < MAX_TIME; i++) {
        move_elevators(elevators);
        print_elevator_status(elevators);
        sleep(1);
    }

    return 0;
}