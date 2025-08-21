//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floor;
    int direction;
} Request;

typedef struct {
    int current_floor;
    int destination_floor;
    int direction;
} Elevator;

void print_request(Request request) {
    printf("Request: floor %d, direction %d\n", request.floor, request.direction);
}

void print_elevator(Elevator elevator) {
    printf("Elevator: current floor %d, destination floor %d, direction %d\n", elevator.current_floor, elevator.destination_floor, elevator.direction);
}

int main() {
    srand(time(NULL));

    // Initialize the elevator
    Elevator elevator = {0, 0, 0};

    // Create a queue of requests
    Request requests[10];
    for (int i = 0; i < 10; i++) {
        requests[i].floor = rand() % 10;
        requests[i].direction = rand() % 2;
    }

    // Process the requests
    for (int i = 0; i < 10; i++) {
        // Print the request
        print_request(requests[i]);

        // Update the elevator's state
        elevator.destination_floor = requests[i].floor;
        elevator.direction = requests[i].direction;

        // Move the elevator
        while (elevator.current_floor != elevator.destination_floor) {
            if (elevator.direction == 1) {
                elevator.current_floor++;
            } else {
                elevator.current_floor--;
            }

            // Print the elevator's state
            print_elevator(elevator);
        }
    }

    return 0;
}