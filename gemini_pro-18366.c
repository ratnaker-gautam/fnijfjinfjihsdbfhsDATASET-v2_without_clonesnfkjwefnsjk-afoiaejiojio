//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define MIN_FLOOR 1
#define MAX_FLOOR 10
#define NUM_ELEVATORS 2
#define MIN_ELEVATOR_SPEED 1
#define MAX_ELEVATOR_SPEED 5
#define MIN_PASSENGERS_PER_FLOOR 0
#define MAX_PASSENGERS_PER_FLOOR 5

typedef struct {
    int floor;
    int direction;
} Request;

typedef struct {
    int current_floor;
    int destination_floor;
    int speed;
    int passengers;
} Elevator;

Request requests[NUM_FLOORS];
Elevator elevators[NUM_ELEVATORS];

void initialize() {
    // Initialize the requests array
    for (int i = 0; i < NUM_FLOORS; i++) {
        requests[i].floor = i;
        requests[i].direction = 0;
    }

    // Initialize the elevators array
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 1;
        elevators[i].speed = 1;
        elevators[i].passengers = 0;
    }
}

void generate_requests() {
    // Generate a random number of requests for each floor
    for (int i = 0; i < NUM_FLOORS; i++) {
        int num_requests = rand() % (MAX_PASSENGERS_PER_FLOOR - MIN_PASSENGERS_PER_FLOOR + 1) + MIN_PASSENGERS_PER_FLOOR;

        // Generate a random direction for each request
        for (int j = 0; j < num_requests; j++) {
            int direction = rand() % 2;
            requests[i].direction = direction;
        }
    }
}

void assign_requests() {
    // Assign requests to elevators based on their current floor and direction
    for (int i = 0; i < NUM_FLOORS; i++) {
        if (requests[i].direction == 0) {
            // Request is going down
            for (int j = 0; j < NUM_ELEVATORS; j++) {
                if (elevators[j].current_floor >= i && elevators[j].current_floor < requests[i].floor) {
                    elevators[j].destination_floor = requests[i].floor;
                    break;
                }
            }
        } else {
            // Request is going up
            for (int j = 0; j < NUM_ELEVATORS; j++) {
                if (elevators[j].current_floor <= i && elevators[j].current_floor > requests[i].floor) {
                    elevators[j].destination_floor = requests[i].floor;
                    break;
                }
            }
        }
    }
}

void move_elevators() {
    // Move the elevators one floor closer to their destination floor
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].current_floor < elevators[i].destination_floor) {
            elevators[i].current_floor++;
        } else if (elevators[i].current_floor > elevators[i].destination_floor) {
            elevators[i].current_floor--;
        }
    }
}

void print_elevator_status() {
    // Print the current state of the elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d:\n", i);
        printf("  Current floor: %d\n", elevators[i].current_floor);
        printf("  Destination floor: %d\n", elevators[i].destination_floor);
        printf("  Speed: %d\n", elevators[i].speed);
        printf("  Passengers: %d\n", elevators[i].passengers);
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the simulation
    initialize();

    // Generate requests
    generate_requests();

    // Assign requests to elevators
    assign_requests();

    // Move the elevators
    move_elevators();

    // Print the elevator status
    print_elevator_status();

    return 0;
}