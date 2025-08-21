//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MIN_WAIT_TIME 1
#define MAX_WAIT_TIME 5

struct elevator {
    int current_floor;
    int destination_floor;
    int moving;
};

void initialize_elevators(struct elevator elevators[]) {
    for(int i=0; i<NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 0;
        elevators[i].moving = 0;
    }
}

void print_elevator_status(struct elevator elevators[]) {
    for(int i=0; i<NUM_ELEVATORS; i++) {
        printf("Elevator %d: ", i+1);
        if(elevators[i].moving) {
            printf("Moving from %d to %d\n", elevators[i].current_floor, elevators[i].destination_floor);
        } else {
            printf("Stopped at %d\n", elevators[i].current_floor);
        }
    }
}

int get_passenger_wait_time() {
    return rand() % (MAX_WAIT_TIME - MIN_WAIT_TIME + 1) + MIN_WAIT_TIME;
}

void simulate_elevators(struct elevator elevators[]) {
    while(1) {
        printf("\nSimulation:\n");
        print_elevator_status(elevators);
        printf("\n");
        for(int i=0; i<NUM_ELEVATORS; i++) {
            if(!elevators[i].moving) {
                int passenger_wait_time = get_passenger_wait_time();
                printf("Passenger waiting at %d for %d seconds\n", i+1, passenger_wait_time);
                sleep(passenger_wait_time);
                int destination_floor = rand() % NUM_FLOORS + 1;
                elevators[i].destination_floor = destination_floor;
                elevators[i].moving = 1;
            }
        }
        for(int i=0; i<NUM_ELEVATORS; i++) {
            if(elevators[i].moving) {
                if(elevators[i].current_floor == elevators[i].destination_floor) {
                    elevators[i].moving = 0;
                } else {
                    elevators[i].current_floor++;
                    if(elevators[i].current_floor > elevators[i].destination_floor) {
                        elevators[i].current_floor = elevators[i].destination_floor;
                    }
                }
            }
        }
    }
}

int main() {
    struct elevator elevators[NUM_ELEVATORS];
    initialize_elevators(elevators);
    srand(time(NULL));
    simulate_elevators(elevators);
    return 0;
}