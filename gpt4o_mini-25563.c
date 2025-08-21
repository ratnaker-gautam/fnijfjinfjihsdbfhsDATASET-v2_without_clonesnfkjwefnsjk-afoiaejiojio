//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct {
    int current_floor;
    int destination_floor;
    bool has_passenger;
} Elevator;

typedef struct {
    int id;
    int desired_floor;
} Passenger;

void init_elevator(Elevator *elevator) {
    elevator->current_floor = 0; // Start at ground floor
    elevator->destination_floor = -1; // No destination
    elevator->has_passenger = false;
}

void request_elevator(Elevator *elevator, Passenger *passenger) {
    elevator->destination_floor = passenger->desired_floor;
    printf("Elevator requested to floor %d by passenger %d.\n", passenger->desired_floor, passenger->id);
}

void move_elevator(Elevator *elevator) {
    while (elevator->current_floor != elevator->destination_floor) {
        if (elevator->current_floor < elevator->destination_floor) {
            elevator->current_floor++;
            printf("Elevator moving up to floor %d...\n", elevator->current_floor);
        } else {
            elevator->current_floor--;
            printf("Elevator moving down to floor %d...\n", elevator->current_floor);
        }
    }
    printf("Elevator has arrived at floor %d.\n", elevator->current_floor);
}

bool board_passenger(Elevator *elevator, Passenger *passenger) {
    if (!elevator->has_passenger) {
        elevator->has_passenger = true;
        elevator->destination_floor = passenger->desired_floor;
        printf("Passenger %d has boarded the elevator on floor %d.\n", passenger->id, elevator->current_floor);
        return true;
    } else {
        printf("Elevator is full! Passenger %d cannot board.\n", passenger->id);
        return false;
    }
}

void disembark_passenger(Elevator *elevator) {
    if (elevator->has_passenger && elevator->current_floor == elevator->destination_floor) {
        printf("Passenger has disembarked on floor %d.\n", elevator->current_floor);
        elevator->has_passenger = false;
        elevator->destination_floor = -1; // Reset destination
    }
}

void simulate_elevator(int num_passengers) {
    Elevator elevator;
    init_elevator(&elevator);

    // Create passengers
    Passenger passengers[MAX_PASSENGERS];
    for (int i = 0; i < num_passengers; i++) {
        passengers[i].id = i + 1;
        passengers[i].desired_floor = rand() % MAX_FLOORS;
        printf("Passenger %d wants to go to floor %d.\n", passengers[i].id, passengers[i].desired_floor);
        
        request_elevator(&elevator, &passengers[i]);

        // Move elevator to pick up the passenger
        move_elevator(&elevator);

        // Board the passenger if elevator is empty
        if (board_passenger(&elevator, &passengers[i])) {
            // Move elevator to the passenger's desired floor
            move_elevator(&elevator);
            // Let the passenger disembark
            disembark_passenger(&elevator);
        }
    }

    // Final status
    printf("All passengers have completed their journeys!\n");
}

int main() {
    srand(time(NULL)); // Seed random number generator

    int number_of_passengers = rand() % MAX_PASSENGERS + 1; // Randomize number of passengers
    printf("Number of passengers to simulate: %d\n", number_of_passengers);

    simulate_elevator(number_of_passengers);

    return 0;
}