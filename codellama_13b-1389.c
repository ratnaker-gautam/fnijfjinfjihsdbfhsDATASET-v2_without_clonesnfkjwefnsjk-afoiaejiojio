//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: cheerful
// Elevator Simulation in a cheerful style
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAX_FLOORS 10
#define MAX_PEOPLE 5
#define MAX_TIME 30

// Structure to represent an elevator
typedef struct {
    int current_floor;
    int destination_floor;
    int people_inside;
} Elevator;

// Function to generate a random integer between min and max (inclusive)
int get_random(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to move the elevator
void move_elevator(Elevator *elevator) {
    if (elevator->destination_floor > elevator->current_floor) {
        elevator->current_floor++;
    } else if (elevator->destination_floor < elevator->current_floor) {
        elevator->current_floor--;
    }
}

// Function to add people to the elevator
void add_people(Elevator *elevator) {
    if (elevator->people_inside < MAX_PEOPLE) {
        elevator->people_inside++;
    }
}

// Function to remove people from the elevator
void remove_people(Elevator *elevator) {
    if (elevator->people_inside > 0) {
        elevator->people_inside--;
    }
}

// Function to generate a random destination floor for the elevator
int get_destination_floor(Elevator *elevator) {
    return get_random(0, MAX_FLOORS - 1);
}

// Function to print the current state of the elevator
void print_elevator_state(Elevator *elevator) {
    printf("Elevator is on floor %d, destination floor is %d, and there are %d people inside.\n", elevator->current_floor, elevator->destination_floor, elevator->people_inside);
}

int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Create the elevator structure
    Elevator elevator;
    elevator.current_floor = 0;
    elevator.destination_floor = get_destination_floor(&elevator);
    elevator.people_inside = 0;

    // Print the initial state of the elevator
    print_elevator_state(&elevator);

    // Start the simulation
    for (int i = 0; i < MAX_TIME; i++) {
        // Move the elevator
        move_elevator(&elevator);

        // Add or remove people from the elevator
        if (get_random(0, 1)) {
            add_people(&elevator);
        } else {
            remove_people(&elevator);
        }

        // Print the current state of the elevator
        print_elevator_state(&elevator);

        // Sleep for a random amount of time
        sleep(get_random(1, 5));
    }

    return 0;
}