//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floor;
    int destination;
    int elevator_id;
} Request;

typedef struct {
    int current_floor;
    int destination_floor;
    int current_direction;
    int elevator_id;
} Elevator;

int main() {
    srand(time(NULL));
    int num_floors = rand() % 21 + 10;
    int num_elevators = rand() % 5 + 1;
    int num_requests = rand() % 50 + 1;
    Elevator elevators[num_elevators];
    Request requests[num_requests];

    for (int i = 0; i < num_elevators; i++) {
        elevators[i].current_floor = rand() % num_floors;
        elevators[i].destination_floor = 0;
        elevators[i].current_direction = rand() % 2;
        elevators[i].elevator_id = i;
    }

    for (int i = 0; i < num_requests; i++) {
        requests[i].floor = rand() % num_floors;
        requests[i].destination = rand() % num_floors;
        requests[i].elevator_id = rand() % num_elevators;
    }

    int current_time = 0;
    int current_floor = 0;
    int current_elevator = 0;

    while (1) {
        for (int i = 0; i < num_elevators; i++) {
            if (elevators[i].destination_floor == current_floor) {
                current_elevator = i;
                break;
            }
        }

        if (current_elevator!= 0) {
            if (elevators[current_elevator].current_direction == 0) {
                current_floor++;
            } else {
                current_floor--;
            }

            if (current_floor == elevators[current_elevator].destination_floor) {
                elevators[current_elevator].destination_floor = 0;
                elevators[current_elevator].current_direction = rand() % 2;
            }
        } else {
            for (int i = 0; i < num_elevators; i++) {
                if (elevators[i].destination_floor == 0) {
                    current_elevator = i;
                    break;
                }
            }

            if (current_elevator!= 0) {
                elevators[current_elevator].destination_floor = requests[current_time % num_requests].floor;
                elevators[current_elevator].current_direction = (elevators[current_elevator].current_floor < elevators[current_elevator].destination_floor)? 0 : 1;
            }
        }

        current_time++;
    }

    return 0;
}