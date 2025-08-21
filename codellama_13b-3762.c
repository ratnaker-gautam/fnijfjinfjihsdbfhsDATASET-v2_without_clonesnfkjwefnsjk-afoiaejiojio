//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 5

typedef struct {
    int floor;
    int direction;
} request_t;

void print_request(request_t req) {
    if (req.direction == 0) {
        printf("Down to floor %d\n", req.floor);
    } else {
        printf("Up to floor %d\n", req.floor);
    }
}

void simulate_elevator(request_t *requests, int n_requests) {
    int current_floor = 0;
    int i;

    for (i = 0; i < n_requests; i++) {
        request_t req = requests[i];
        if (req.direction == 0) {
            if (req.floor < current_floor) {
                printf("Down to floor %d\n", req.floor);
                current_floor = req.floor;
            } else {
                printf("Already at floor %d\n", current_floor);
            }
        } else {
            if (req.floor > current_floor) {
                printf("Up to floor %d\n", req.floor);
                current_floor = req.floor;
            } else {
                printf("Already at floor %d\n", current_floor);
            }
        }
    }
}

int main() {
    request_t requests[] = {
        {1, 0}, {2, 0}, {3, 0}, {4, 0}, {5, 0}, {6, 0}, {7, 0}, {8, 0}, {9, 0}, {10, 0},
        {5, 1}, {4, 1}, {3, 1}, {2, 1}, {1, 1}, {0, 1}, {-1, 1}, {-2, 1}, {-3, 1}, {-4, 1},
    };
    int n_requests = sizeof(requests) / sizeof(request_t);

    simulate_elevator(requests, n_requests);

    return 0;
}