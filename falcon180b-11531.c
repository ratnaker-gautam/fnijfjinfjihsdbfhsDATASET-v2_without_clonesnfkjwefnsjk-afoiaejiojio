//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUILDING_HEIGHT 10
#define NUM_ELEVATORS 3
#define ELEVATOR_SPEED 1
#define ELEVATOR_CAPACITY 4

typedef struct {
    int current_floor;
    int destination_floor;
    int passengers;
} Elevator;

int main() {
    srand(time(NULL));
    Elevator elevators[NUM_ELEVATORS];
    int passengers[NUM_ELEVATORS];
    int num_passengers = 0;
    for(int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % BUILDING_HEIGHT;
        elevators[i].destination_floor = elevators[i].current_floor;
        elevators[i].passengers = 0;
    }

    int num_floors = rand() % BUILDING_HEIGHT + 1;
    int num_requests = 0;
    while(num_requests < num_floors * 2) {
        int elevator_index = rand() % NUM_ELEVATORS;
        if(elevators[elevator_index].passengers < ELEVATOR_CAPACITY) {
            int floor = rand() % BUILDING_HEIGHT;
            elevators[elevator_index].destination_floor = floor;
            num_requests++;
        }
    }

    for(int i = 0; i < NUM_ELEVATORS; i++) {
        if(elevators[i].passengers > 0) {
            num_passengers++;
            int j;
            for(j = 0; j < i; j++) {
                if(elevators[j].passengers == 0) {
                    break;
                }
            }
            if(j == i) {
                elevators[i].current_floor = elevators[i].destination_floor;
            }
        }
    }

    int num_moves = 0;
    while(num_moves < num_passengers) {
        for(int i = 0; i < NUM_ELEVATORS; i++) {
            if(elevators[i].passengers > 0) {
                if(elevators[i].current_floor == elevators[i].destination_floor) {
                    elevators[i].current_floor = rand() % BUILDING_HEIGHT;
                    elevators[i].destination_floor = rand() % BUILDING_HEIGHT;
                } else {
                    elevators[i].current_floor += ELEVATOR_SPEED;
                    if(elevators[i].current_floor > elevators[i].destination_floor) {
                        elevators[i].current_floor = elevators[i].destination_floor;
                    }
                }
                num_moves++;
            }
        }
    }

    return 0;
}