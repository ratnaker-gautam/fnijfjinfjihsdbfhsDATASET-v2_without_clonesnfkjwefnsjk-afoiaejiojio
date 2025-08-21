//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10
#define MAX_WAIT_TIME 5

typedef struct {
    int floor;
    int direction;
    int capacity;
    int num_passengers;
} elevator;

elevator elevators[NUM_ELEVATORS];

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = rand() % NUM_FLOORS;
        elevators[i].direction = rand() % 2;
        elevators[i].capacity = MAX_PASSENGERS;
        elevators[i].num_passengers = 0;
    }
}

void print_elevator_status() {
    printf("Elevator status:\n");
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: ", i + 1);
        if (elevators[i].direction == 0) {
            printf("going up\n");
        } else {
            printf("going down\n");
        }
        printf("Current floor: %d, Capacity: %d, Passengers: %d\n", elevators[i].floor, elevators[i].capacity, elevators[i].num_passengers);
    }
}

void simulate_elevators(int num_passengers, int wait_time) {
    srand(time(NULL));
    initialize_elevators();
    int num_floors_covered = 0;
    while (num_floors_covered < NUM_FLOORS * 2) {
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].num_passengers < elevators[i].capacity) {
                if (elevators[i].direction == 0 && elevators[i].floor > 0) {
                    elevators[i].floor--;
                    num_floors_covered++;
                } else if (elevators[i].direction == 1 && elevators[i].floor < NUM_FLOORS - 1) {
                    elevators[i].floor++;
                    num_floors_covered++;
                }
            } else {
                if (elevators[i].direction == 0) {
                    elevators[i].floor++;
                } else {
                    elevators[i].floor--;
                }
            }
        }
        print_elevator_status();
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].num_passengers == 0) {
                if (num_passengers > 0) {
                    elevators[i].num_passengers = rand() % MAX_PASSENGERS + 1;
                    num_passengers--;
                }
            }
        }
        if (num_passengers == 0) {
            break;
        }
        if (wait_time > 0) {
            sleep(wait_time);
        }
    }
    printf("Total floors covered: %d\n", num_floors_covered);
}

int main() {
    int num_passengers = rand() % MAX_PASSENGERS + 1;
    int wait_time = rand() % MAX_WAIT_TIME + 1;
    printf("Number of passengers: %d, Wait time (in seconds): %d\n", num_passengers, wait_time);
    simulate_elevators(num_passengers, wait_time);
    return 0;
}