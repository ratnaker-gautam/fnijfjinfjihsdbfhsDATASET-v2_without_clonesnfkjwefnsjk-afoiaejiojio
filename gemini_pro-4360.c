//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 3

typedef struct {
    int floor;
    bool up;
    bool down;
} Request;

typedef struct {
    int current_floor;
    Request requests[MAX_FLOORS];
} Elevator;

Elevator elevators[MAX_ELEVATORS];

void initialize_elevators() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].current_floor = 1;
        for (int j = 0; j < MAX_FLOORS; j++) {
            elevators[i].requests[j] = (Request){0, false, false};
        }
    }
}

void handle_request(int floor, bool up) {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        if (elevators[i].current_floor == floor) {
            if (up) {
                elevators[i].requests[floor].up = true;
            } else {
                elevators[i].requests[floor].down = true;
            }
            return;
        }
    }

    // No elevator is on the current floor, find the closest one
    int closest_elevator = -1;
    int closest_distance = MAX_FLOORS;
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        int distance = abs(elevators[i].current_floor - floor);
        if (distance < closest_distance) {
            closest_elevator = i;
            closest_distance = distance;
        }
    }

    if (up) {
        elevators[closest_elevator].requests[floor].up = true;
    } else {
        elevators[closest_elevator].requests[floor].down = true;
    }
}

void move_elevators() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        // Check if the elevator is idle
        bool idle = true;
        for (int j = 0; j < MAX_FLOORS; j++) {
            if (elevators[i].requests[j].up || elevators[i].requests[j].down) {
                idle = false;
                break;
            }
        }

        if (idle) {
            continue;
        }

        // Find the next floor to go to
        int next_floor = -1;
        for (int j = elevators[i].current_floor; j < MAX_FLOORS; j++) {
            if (elevators[i].requests[j].up) {
                next_floor = j;
                break;
            }
        }

        if (next_floor == -1) {
            for (int j = elevators[i].current_floor - 1; j >= 0; j--) {
                if (elevators[i].requests[j].down) {
                    next_floor = j;
                    break;
                }
            }
        }

        if (next_floor == -1) {
            continue;
        }

        // Move the elevator to the next floor
        elevators[i].current_floor = next_floor;

        // Clear the request for the current floor
        elevators[i].requests[next_floor].up = false;
        elevators[i].requests[next_floor].down = false;
    }
}

void print_elevators() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        printf("Elevator %d: ", i + 1);
        for (int j = 0; j < MAX_FLOORS; j++) {
            if (elevators[i].requests[j].up) {
                printf("UP %d ", j);
            }
            if (elevators[i].requests[j].down) {
                printf("DOWN %d ", j);
            }
        }
        printf("\n");
    }
}

int main() {
    initialize_elevators();

    // Handle some requests
    handle_request(3, true);
    handle_request(7, false);
    handle_request(5, true);

    // Move the elevators
    move_elevators();

    // Print the elevator status
    print_elevators();

    return 0;
}