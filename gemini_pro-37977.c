//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ELEVATOR_CAPACITY 5
#define FLOORS 10

typedef struct Elevator {
    int current_floor;
    int destination_floor;
    int num_passengers;
    int passengers[ELEVATOR_CAPACITY];
} Elevator;

Elevator elevator;

void initialize_elevator() {
    elevator.current_floor = 0;
    elevator.destination_floor = -1;
    elevator.num_passengers = 0;
}

void add_passenger(int floor) {
    if (elevator.num_passengers < ELEVATOR_CAPACITY) {
        elevator.passengers[elevator.num_passengers] = floor;
        elevator.num_passengers++;
    } else {
        printf("Elevator is full!\n");
    }
}

void remove_passenger(int floor) {
    int i;
    for (i = 0; i < elevator.num_passengers; i++) {
        if (elevator.passengers[i] == floor) {
            elevator.passengers[i] = elevator.passengers[elevator.num_passengers - 1];
            elevator.num_passengers--;
            break;
        }
    }
}

void move_elevator() {
    if (elevator.destination_floor == -1) {
        return;
    }

    if (elevator.current_floor < elevator.destination_floor) {
        elevator.current_floor++;
    } else if (elevator.current_floor > elevator.destination_floor) {
        elevator.current_floor--;
    }

    // Check if we have reached our destination floor
    if (elevator.current_floor == elevator.destination_floor) {
        // Remove any passengers who are getting off
        int i;
        for (i = 0; i < elevator.num_passengers; i++) {
            if (elevator.passengers[i] == elevator.destination_floor) {
                remove_passenger(elevator.destination_floor);
            }
        }

        // Set our destination floor to -1 to indicate that we are not currently moving
        elevator.destination_floor = -1;
    }
}

void print_elevator_status() {
    printf("Elevator status:\n");
    printf("Current floor: %d\n", elevator.current_floor);
    printf("Destination floor: %d\n", elevator.destination_floor);
    printf("Number of passengers: %d\n", elevator.num_passengers);
    printf("Passengers: ");
    int i;
    for (i = 0; i < elevator.num_passengers; i++) {
        printf("%d ", elevator.passengers[i]);
    }
    printf("\n");
}

int main() {
    // Initialize the elevator
    initialize_elevator();

    // Add some passengers
    add_passenger(3);
    add_passenger(5);
    add_passenger(7);

    // Set the destination floor
    elevator.destination_floor = 9;

    // Move the elevator until it reaches its destination
    while (elevator.destination_floor != -1) {
        move_elevator();
        print_elevator_status();
    }

    return 0;
}