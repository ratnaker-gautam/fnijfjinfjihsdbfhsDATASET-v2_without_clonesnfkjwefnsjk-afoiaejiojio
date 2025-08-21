//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    bool up;
} Request;

typedef struct {
    int floor;
    int num_passengers;
    Request* requests[MAX_PASSENGERS];
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].num_passengers = 0;
        for (int j = 0; j < MAX_PASSENGERS; j++) {
            elevators[i].requests[j] = NULL;
        }
    }
}

void add_request(int floor, bool up) {
    Request* request = malloc(sizeof(Request));
    request->floor = floor;
    request->up = up;

    // Find the closest elevator to the request
    int closest_elevator = -1;
    int min_distance = NUM_FLOORS;
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        int distance = abs(elevators[i].floor - floor);
        if (distance < min_distance) {
            closest_elevator = i;
            min_distance = distance;
        }
    }

    // Add the request to the closest elevator
    elevators[closest_elevator].requests[elevators[closest_elevator].num_passengers] = request;
    elevators[closest_elevator].num_passengers++;
}

void move_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        Elevator* elevator = &elevators[i];

        // If the elevator is empty, then it should go to the floor with the closest request
        if (elevator->num_passengers == 0) {
            int closest_floor = -1;
            int min_distance = NUM_FLOORS;
            for (int j = 0; j < MAX_PASSENGERS; j++) {
                Request* request = elevator->requests[j];
                if (request != NULL) {
                    int distance = abs(elevator->floor - request->floor);
                    if (distance < min_distance) {
                        closest_floor = request->floor;
                        min_distance = distance;
                    }
                }
            }

            // If there is a request to go to a floor, then move the elevator to that floor
            if (closest_floor != -1) {
                elevator->floor = closest_floor;
            }
        }
        // If the elevator is not empty, then it should move to the next floor with a request
        else {
            int next_floor = -1;
            int min_distance = NUM_FLOORS;
            for (int j = 0; j < elevator->num_passengers; j++) {
                Request* request = elevator->requests[j];
                if (request != NULL) {
                    int distance = abs(elevator->floor - request->floor);
                    if (distance < min_distance) {
                        next_floor = request->floor;
                        min_distance = distance;
                    }
                }
            }

            // If there is a request to go to a floor, then move the elevator to that floor
            if (next_floor != -1) {
                elevator->floor = next_floor;

                // Remove the request from the elevator
                for (int j = 0; j < elevator->num_passengers; j++) {
                    Request* request = elevator->requests[j];
                    if (request != NULL && request->floor == next_floor) {
                        elevator->requests[j] = NULL;
                        elevator->num_passengers--;
                        break;
                    }
                }
            }
        }
    }
}

void print_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        Elevator* elevator = &elevators[i];
        printf("Elevator %d: floor %d, passengers %d\n", i + 1, elevator->floor, elevator->num_passengers);
        for (int j = 0; j < elevator->num_passengers; j++) {
            Request* request = elevator->requests[j];
            printf("    Request: floor %d, up %d\n", request->floor, request->up);
        }
    }
}

int main() {
    init_elevators();

    add_request(3, true);
    add_request(7, false);
    add_request(2, true);
    add_request(5, false);

    move_elevators();

    print_elevators();

    return 0;
}