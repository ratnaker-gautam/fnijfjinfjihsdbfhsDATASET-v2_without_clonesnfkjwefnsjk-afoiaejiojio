//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5
#define MIN_FLOOR 0
#define MAX_FLOOR 9

typedef struct {
    int floor;
    bool up;
} Request;

typedef struct {
    int current_floor;
    int destination_floor;
    bool moving_up;
    int num_passengers;
    Request requests[MAX_PASSENGERS];
} Elevator;

Elevator elevator = {0, 0, false, 0, {{0, false}}};

void initialize_elevator() {
    elevator.current_floor = 0;
    elevator.destination_floor = 0;
    elevator.moving_up = false;
    elevator.num_passengers = 0;
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        elevator.requests[i].floor = 0;
        elevator.requests[i].up = false;
    }
}

void add_request(int floor, bool up) {
    if (elevator.num_passengers < MAX_PASSENGERS) {
        elevator.requests[elevator.num_passengers].floor = floor;
        elevator.requests[elevator.num_passengers].up = up;
        elevator.num_passengers++;
    }
}

void move_elevator() {
    if (elevator.num_passengers == 0) {
        return;
    }

    if (elevator.moving_up) {
        elevator.current_floor++;
    } else {
        elevator.current_floor--;
    }

    for (int i = 0; i < elevator.num_passengers; i++) {
        if (elevator.requests[i].floor == elevator.current_floor && elevator.requests[i].up == elevator.moving_up) {
            // Passenger has reached their destination
            for (int j = i; j < elevator.num_passengers - 1; j++) {
                elevator.requests[j] = elevator.requests[j + 1];
            }
            elevator.num_passengers--;
            i--;
        }
    }

    // Check if the elevator has reached its destination floor
    if (elevator.current_floor == elevator.destination_floor) {
        elevator.moving_up = false;
        elevator.destination_floor = 0;
    }

    // Find the next destination floor
    int next_floor = elevator.current_floor;
    for (int i = 0; i < elevator.num_passengers; i++) {
        if (elevator.requests[i].floor > next_floor) {
            next_floor = elevator.requests[i].floor;
        }
    }

    if (next_floor > elevator.current_floor) {
        elevator.moving_up = true;
    } else {
        elevator.moving_up = false;
    }

    elevator.destination_floor = next_floor;
}

void print_elevator_status() {
    printf("Current floor: %d\n", elevator.current_floor);
    printf("Destination floor: %d\n", elevator.destination_floor);
    printf("Moving up: %s\n", elevator.moving_up ? "true" : "false");
    printf("Number of passengers: %d\n", elevator.num_passengers);
    for (int i = 0; i < elevator.num_passengers; i++) {
        printf("  Passenger %d: floor %d, up %s\n", i + 1, elevator.requests[i].floor, elevator.requests[i].up ? "true" : "false");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    initialize_elevator();

    // Add some random requests
    for (int i = 0; i < 10; i++) {
        int floor = rand() % MAX_FLOORS;
        bool up = rand() % 2;
        add_request(floor, up);
    }

    // Move the elevator until there are no more requests
    while (elevator.num_passengers > 0) {
        move_elevator();
        print_elevator_status();
    }

    return 0;
}