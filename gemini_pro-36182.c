//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Elevator states
#define IDLE 0
#define UP 1
#define DOWN -1

// Maximum number of floors
#define MAX_FLOORS 10

// Maximum number of passengers
#define MAX_PASSENGERS 5

// Elevator structure
typedef struct {
    int state;        // Current state of the elevator
    int floor;        // Current floor of the elevator
    int passengers;   // Number of passengers in the elevator
    int destinations[MAX_PASSENGERS];  // Destination floors of the passengers
} Elevator;

// Passenger structure
typedef struct {
    int floor;      // Current floor of the passenger
    int destination; // Destination floor of the passenger
} Passenger;

// Initialize the elevator
void init_elevator(Elevator *elevator) {
    elevator->state = IDLE;
    elevator->floor = 0;
    elevator->passengers = 0;
}

// Initialize a passenger
void init_passenger(Passenger *passenger, int floor, int destination) {
    passenger->floor = floor;
    passenger->destination = destination;
}

// Add a passenger to the elevator
void add_passenger(Elevator *elevator, Passenger *passenger) {
    elevator->destinations[elevator->passengers++] = passenger->destination;
}

// Remove a passenger from the elevator
void remove_passenger(Elevator *elevator, Passenger *passenger) {
    int i;
    for (i = 0; i < elevator->passengers; i++) {
        if (elevator->destinations[i] == passenger->destination) {
            // Found the passenger, remove them from the array
            for (; i < elevator->passengers - 1; i++) {
                elevator->destinations[i] = elevator->destinations[i + 1];
            }
            elevator->passengers--;
            return;
        }
    }
}

// Move the elevator up one floor
void move_up(Elevator *elevator) {
    elevator->floor++;
}

// Move the elevator down one floor
void move_down(Elevator *elevator) {
    elevator->floor--;
}

// Check if the elevator is at a passenger's destination floor
int is_at_destination(Elevator *elevator, Passenger *passenger) {
    return elevator->floor == passenger->destination;
}

// Check if the elevator is empty
int is_empty(Elevator *elevator) {
    return elevator->passengers == 0;
}

// Simulate the elevator
void simulate_elevator(Elevator *elevator, Passenger *passengers, int num_passengers) {
    int i;
    
    // Initialize the random number generator
    srand(time(NULL));
    
    // Loop until the elevator is empty
    while (!is_empty(elevator)) {
        // Check each passenger
        for (i = 0; i < num_passengers; i++) {
            // If the passenger is at their destination floor, remove them from the elevator
            if (is_at_destination(elevator, &passengers[i])) {
                remove_passenger(elevator, &passengers[i]);
                
                // If the elevator is now empty, set it to the IDLE state
                if (is_empty(elevator)) {
                    elevator->state = IDLE;
                }
            }
        }
        
        // If the elevator is idle, check if there are any passengers waiting on any floors
        if (elevator->state == IDLE) {
            for (i = 0; i < num_passengers; i++) {
                // If the passenger is waiting on a floor, add them to the elevator
                if (passengers[i].floor == elevator->floor) {
                    add_passenger(elevator, &passengers[i]);
                    
                    // Set the elevator state to UP or DOWN depending on the passenger's destination
                    if (passengers[i].destination > elevator->floor) {
                        elevator->state = UP;
                    } else {
                        elevator->state = DOWN;
                    }
                }
            }
        }
        
        // Move the elevator
        switch (elevator->state) {
            case UP:
                move_up(elevator);
                break;
            case DOWN:
                move_down(elevator);
                break;
        }
        
        // Print the elevator's current state
        printf("Elevator is on floor %d and has %d passengers:", elevator->floor, elevator->passengers);
        for (i = 0; i < elevator->passengers; i++) {
            printf(" %d", elevator->destinations[i]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Create the elevator and passengers
    Elevator elevator;
    Passenger passengers[MAX_PASSENGERS];
    
    // Initialize the elevator and passengers
    init_elevator(&elevator);
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        init_passenger(&passengers[i], rand() % MAX_FLOORS, rand() % MAX_FLOORS);
    }
    
    // Simulate the elevator
    simulate_elevator(&elevator, passengers, MAX_PASSENGERS);
    
    return 0;
}