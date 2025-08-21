//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FLOOR_COUNT 10
#define ELEVATOR_COUNT 3
#define MAX_REQUESTS 100

typedef struct request {
    int floor;
    int elevator;
    int time;
} Request;

typedef struct elevator {
    int current_floor;
    int destination_floor;
    int status; // 0 = idle, 1 = moving up, 2 = moving down
} Elevator;

Request requests[MAX_REQUESTS];
Elevator elevators[ELEVATOR_COUNT];

void initialize_elevators() {
    for (int i = 0; i < ELEVATOR_COUNT; i++) {
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 1;
        elevators[i].status = 0;
    }
}

void generate_requests() {
    srand(time(NULL));
    for (int i = 0; i < MAX_REQUESTS; i++) {
        requests[i].floor = rand() % FLOOR_COUNT + 1;
        requests[i].elevator = rand() % ELEVATOR_COUNT;
        requests[i].time = rand() % 100;
    }
}

void sort_requests(Request* requests, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (requests[i].time > requests[j].time) {
                Request temp = requests[i];
                requests[i] = requests[j];
                requests[j] = temp;
            }
        }
    }
}

void handle_request(Request request, Elevator* elevators) {
    int elevator_index = request.elevator;
    Elevator* elevator = &elevators[elevator_index];

    if (elevator->status == 0) {
        elevator->current_floor = request.floor;
        elevator->destination_floor = request.floor;
        elevator->status = 1;
    } else if (elevator->current_floor == request.floor && elevator->destination_floor > request.floor) {
        elevator->destination_floor = request.floor;
    } else if (elevator->current_floor == request.floor && elevator->destination_floor < request.floor) {
        elevator->destination_floor = request.floor;
    }
}

int main() {
    initialize_elevators();
    generate_requests();
    sort_requests(requests, MAX_REQUESTS);

    for (int i = 0; i < MAX_REQUESTS; i++) {
        handle_request(requests[i], elevators);
    }

    return 0;
}