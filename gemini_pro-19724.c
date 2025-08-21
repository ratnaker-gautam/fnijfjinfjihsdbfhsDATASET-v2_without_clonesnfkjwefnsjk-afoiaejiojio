//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>

// Elevator states
#define ELEVATOR_IDLE 0
#define ELEVATOR_MOVING 1
#define ELEVATOR_DOOR_OPEN 2

// Direction
#define ELEVATOR_UP 1
#define ELEVATOR_DOWN -1

typedef struct {
    int floor;
    int direction;
    bool is_occupied;
} Elevator;

// Global variables
Elevator elevator = {0, ELEVATOR_IDLE, false};
int num_floors = 10;
int num_passengers = 10;
int passengers[10] = {0};

// Function prototypes
void initialize_elevator();
void initialize_passengers();
void simulate_elevator();

int main() {
    initialize_elevator();
    initialize_passengers();
    simulate_elevator();
    return 0;
}

void initialize_elevator() {
    elevator.floor = 0;
    elevator.direction = ELEVATOR_IDLE;
    elevator.is_occupied = false;
}

void initialize_passengers() {
    for (int i = 0; i < num_passengers; i++) {
        passengers[i] = rand() % num_floors;
    }
}

void simulate_elevator() {
    while (true) {
        // Check if the elevator is idle
        if (elevator.direction == ELEVATOR_IDLE) {
            // Check if there are any passengers waiting
            for (int i = 0; i < num_passengers; i++) {
                if (passengers[i] != elevator.floor) {
                    // Request elevator
                    elevator.direction = (passengers[i] > elevator.floor) ? ELEVATOR_UP : ELEVATOR_DOWN;
                    elevator.is_occupied = true;
                    break;
                }
            }
        }

        // Move the elevator
        if (elevator.direction != ELEVATOR_IDLE) {
            elevator.floor += elevator.direction;

            // Check if the elevator has reached its destination
            if ((elevator.direction == ELEVATOR_UP && elevator.floor == num_floors - 1) ||
                (elevator.direction == ELEVATOR_DOWN && elevator.floor == 0)) {
                elevator.direction = ELEVATOR_IDLE;
            }
        }

        // Open the door
        if (elevator.floor == passengers[0]) {
            elevator.is_occupied = false;
            passengers[0] = -1;

            // Close the door
            sleep(1);
        }

        // Print the elevator status
        printf("Elevator: %d\n", elevator.floor);
        for (int i = 0; i < num_passengers; i++) {
            printf("Passenger %d: %d\n", i, passengers[i]);
        }
        printf("\n");

        // Sleep for a while
        sleep(1);
    }
}