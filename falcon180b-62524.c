//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 20
#define MAX_PASSENGERS 10

// Define the structure for the elevator
typedef struct {
    int floor;
    int direction;
    int speed;
    int passengers;
    int capacity;
} Elevator;

// Function to initialize the elevator
void init_elevator(Elevator *elevator) {
    elevator->floor = 0;
    elevator->direction = 1;
    elevator->speed = 5;
    elevator->passengers = 0;
    elevator->capacity = MAX_PASSENGERS;
}

// Function to move the elevator
void move_elevator(Elevator *elevator) {
    if (elevator->direction == 1) {
        elevator->floor++;
    } else {
        elevator->floor--;
    }
    if (elevator->floor >= MAX_FLOORS) {
        elevator->floor = MAX_FLOORS - 1;
    } else if (elevator->floor < 0) {
        elevator->floor = 0;
    }
}

// Function to check if the elevator has reached its destination
int is_destination_reached(Elevator *elevator, int destination) {
    if (elevator->floor == destination) {
        return 1;
    } else {
        return 0;
    }
}

// Function to simulate the elevator
void simulate_elevator(Elevator *elevator) {
    int destination, i;
    srand(time(NULL));
    destination = rand() % MAX_FLOORS;
    printf("Elevator is at floor %d, going to floor %d\n", elevator->floor, destination);
    while (!is_destination_reached(elevator, destination)) {
        move_elevator(elevator);
        printf("Elevator is at floor %d\n", elevator->floor);
        if (elevator->passengers == 0) {
            printf("Elevator is empty\n");
        } else {
            printf("Elevator has %d passengers\n", elevator->passengers);
        }
        if (elevator->floor == destination) {
            printf("Elevator has reached its destination\n");
            break;
        }
    }
}

// Main function
int main() {
    Elevator elevator;
    init_elevator(&elevator);
    simulate_elevator(&elevator);
    return 0;
}