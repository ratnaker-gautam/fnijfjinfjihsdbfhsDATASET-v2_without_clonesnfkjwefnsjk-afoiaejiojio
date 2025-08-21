//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_FLOORS 10
#define MAX_CAPACITY 5

typedef struct {
    int current_floor;
    int requested_floor;
    int passengers;
} Elevator;

void print_elevator_status(Elevator *elevator) {
    printf("\n======= Elevator Status =======\n");
    printf("Current Floor: %d\n", elevator->current_floor);
    printf("Requested Floor: %d\n", elevator->requested_floor);
    printf("Passengers: %d\n", elevator->passengers);
    printf("===============================\n");
}

void request_floor(Elevator *elevator, int floor) {
    if (floor < 0 || floor >= MAX_FLOORS) {
        printf("Invalid floor requested. Please choose between 0 and %d.\n", MAX_FLOORS - 1);
        return;
    }
    elevator->requested_floor = floor;
    printf("Floor %d has been requested.\n", floor);
}

void board_passengers(Elevator *elevator, int number_of_passengers) {
    if (elevator->passengers + number_of_passengers > MAX_CAPACITY) {
        printf("Cannot board %d passengers, exceeding capacity!\n", number_of_passengers);
    } else {
        elevator->passengers += number_of_passengers;
        printf("%d passengers boarded the elevator. Total: %d\n", number_of_passengers, elevator->passengers);
    }
}

void exit_passengers(Elevator *elevator, int number_of_passengers) {
    if (number_of_passengers > elevator->passengers) {
        printf("Cannot exit %d passengers, not enough in the elevator!\n", number_of_passengers);
    } else {
        elevator->passengers -= number_of_passengers;
        printf("%d passengers exited the elevator. Remaining: %d\n", number_of_passengers, elevator->passengers);
    }
}

void simulate_elevator(Elevator *elevator) {
    while (1) {
        if (elevator->requested_floor != elevator->current_floor) {
            printf("Elevator moving from Floor %d to Floor %d...\n", elevator->current_floor, elevator->requested_floor);
            
            // Simulating the time taken to move between floors.
            sleep(2); // Simulate 2 seconds travel time  

            elevator->current_floor = elevator->requested_floor;
            print_elevator_status(elevator);
            elevator->requested_floor = -1; // Reset request
        } else {
            printf("Elevator is idle at Floor %d. Waiting for requests...\n", elevator->current_floor);
            sleep(2); // Pause for a while before rechecking for requests
        }
    }
}

int main() {
    Elevator elevator = {0, -1, 0}; // Starting at floor 0, no requests, no passengers
    
    // Simulated requests and events
    request_floor(&elevator, 3);
    board_passengers(&elevator, 4);
    sleep(1); // Simulate time between events
    request_floor(&elevator, 5);
    exit_passengers(&elevator, 2);
    
    // Run the elevator simulation
    simulate_elevator(&elevator);

    return 0;
}