//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_REQUESTS 5

typedef struct {
    int current_floor;
    int requested_floors[MAX_REQUESTS];
    int request_count;
} Elevator;

void init_elevator(Elevator *elevator) {
    elevator->current_floor = 0; // Start at ground floor
    elevator->request_count = 0;
    for (int i = 0; i < MAX_REQUESTS; i++) {
        elevator->requested_floors[i] = -1; // Initialize requests to -1 (no requests)
    }
}

void request_floor(Elevator *elevator, int floor) {
    if (elevator->request_count < MAX_REQUESTS && floor >= 0 && floor < MAX_FLOORS) {
        for (int i = 0; i < MAX_REQUESTS; i++) {
            if (elevator->requested_floors[i] == -1) {
                elevator->requested_floors[i] = floor;
                elevator->request_count++;
                printf("Floor %d requested\n", floor);
                return;
            }
        }
    } else {
        printf("Request failed: Either request limit reached or invalid floor.\n");
    }
}

void service_request(Elevator *elevator) {
    for (int i = 0; i < MAX_REQUESTS; i++) {
        if (elevator->requested_floors[i] != -1) {
            int target_floor = elevator->requested_floors[i];
            printf("Serving request for floor %d\n", target_floor);
            elevator->requested_floors[i] = -1; // Mark request as served
            elevator->request_count--;

            while (elevator->current_floor < target_floor) {
                elevator->current_floor++;
                printf("Elevator going up, current floor: %d\n", elevator->current_floor);
            }

            while (elevator->current_floor > target_floor) {
                elevator->current_floor--;
                printf("Elevator going down, current floor: %d\n", elevator->current_floor);
            }

            printf("Reached floor %d\n", target_floor);
            return; // Exit after serving the first request
        }
    }
    printf("No requests to serve\n");
}

void print_elevator_status(Elevator *elevator) {
    printf("Elevator is currently at floor %d\n", elevator->current_floor);
    printf("Pending requests: ");
    for (int i = 0; i < MAX_REQUESTS; i++) {
        if (elevator->requested_floors[i] != -1) {
            printf("%d ", elevator->requested_floors[i]);
        }
    }
    printf("\n");
}

int main() {
    Elevator elevator;
    init_elevator(&elevator);
    srand(time(NULL));

    // Simulate requesting floors
    for (int i = 0; i < 10; i++) {
        int floor_request = rand() % MAX_FLOORS;
        request_floor(&elevator, floor_request);
        print_elevator_status(&elevator);
        service_request(&elevator);
    }

    return 0;
}