//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Elevator states
#define IDLE 0
#define UP 1
#define DOWN 2

// Maximum number of floors
#define MAX_FLOORS 10

// Maximum number of passengers
#define MAX_PASSENGERS 10

// Data structure to represent a passenger
typedef struct {
    int floor;
    int destination;
} passenger;

// Data structure to represent an elevator
typedef struct {
    int state;
    int current_floor;
    int destination_floor;
    passenger passengers[MAX_PASSENGERS];
    int num_passengers;
} elevator;

// Function to initialize the elevator
void elevator_init(elevator *e) {
    e->state = IDLE;
    e->current_floor = 0;
    e->destination_floor = -1;
    e->num_passengers = 0;
}

// Function to add a passenger to the elevator
void elevator_add_passenger(elevator *e, passenger p) {
    e->passengers[e->num_passengers] = p;
    e->num_passengers++;
}

// Function to remove a passenger from the elevator
void elevator_remove_passenger(elevator *e, int index) {
    for (int i = index; i < e->num_passengers - 1; i++) {
        e->passengers[i] = e->passengers[i + 1];
    }
    e->num_passengers--;
}

// Function to update the elevator's state
void elevator_update(elevator *e) {
    // If the elevator is idle, check if there are any passengers waiting
    if (e->state == IDLE) {
        for (int i = 0; i < e->num_passengers; i++) {
            if (e->passengers[i].floor == e->current_floor) {
                e->state = UP;
                e->destination_floor = e->passengers[i].destination;
                break;
            }
        }
    }

    // If the elevator is moving up, check if it has reached its destination floor
    if (e->state == UP) {
        if (e->current_floor == e->destination_floor) {
            e->state = IDLE;
            for (int i = 0; i < e->num_passengers; i++) {
                if (e->passengers[i].destination == e->current_floor) {
                    elevator_remove_passenger(e, i);
                }
            }
        } else {
            e->current_floor++;
        }
    }

    // If the elevator is moving down, check if it has reached its destination floor
    if (e->state == DOWN) {
        if (e->current_floor == e->destination_floor) {
            e->state = IDLE;
            for (int i = 0; i < e->num_passengers; i++) {
                if (e->passengers[i].destination == e->current_floor) {
                    elevator_remove_passenger(e, i);
                }
            }
        } else {
            e->current_floor--;
        }
    }
}

// Function to print the elevator's state
void elevator_print(elevator *e) {
    printf("Elevator state: %s\n", e->state == IDLE ? "Idle" : e->state == UP ? "Up" : "Down");
    printf("Current floor: %d\n", e->current_floor);
    printf("Destination floor: %d\n", e->destination_floor);
    printf("Number of passengers: %d\n", e->num_passengers);
    for (int i = 0; i < e->num_passengers; i++) {
        printf("Passenger %d: floor %d, destination %d\n", i, e->passengers[i].floor, e->passengers[i].destination);
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an elevator
    elevator e;
    elevator_init(&e);

    // Add some passengers to the elevator
    for (int i = 0; i < 10; i++) {
        passenger p;
        p.floor = rand() % MAX_FLOORS;
        p.destination = rand() % MAX_FLOORS;
        elevator_add_passenger(&e, p);
    }

    // Print the initial state of the elevator
    elevator_print(&e);

    // Update the elevator's state 10 times
    for (int i = 0; i < 10; i++) {
        elevator_update(&e);
        elevator_print(&e);
    }

    return 0;
}