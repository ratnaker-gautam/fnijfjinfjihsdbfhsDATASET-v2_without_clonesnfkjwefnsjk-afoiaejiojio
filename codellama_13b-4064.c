//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define MAX_FLOORS 20
#define MAX_PASSENGERS 10
#define ELEVATOR_SPEED 5 // meters per second
#define ELEVATOR_CAPACITY 5
#define MIN_WAITING_TIME 5 // seconds
#define MAX_WAITING_TIME 30 // seconds

typedef struct {
    int floor;
    bool up;
    int passengers;
} Elevator;

typedef struct {
    int waiting_time;
    int passengers;
} Passenger;

int main() {
    // Initialize elevator and passenger arrays
    Elevator elevators[MAX_FLOORS];
    Passenger passengers[MAX_PASSENGERS];

    // Set initial values for elevators and passengers
    for (int i = 0; i < MAX_FLOORS; i++) {
        elevators[i].floor = i;
        elevators[i].up = true;
        elevators[i].passengers = 0;
    }
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].waiting_time = rand() % (MAX_WAITING_TIME - MIN_WAITING_TIME) + MIN_WAITING_TIME;
        passengers[i].passengers = 0;
    }

    // Simulate the elevator system for 1000 seconds
    for (int t = 0; t < 1000; t++) {
        // Update elevator positions
        for (int i = 0; i < MAX_FLOORS; i++) {
            if (elevators[i].up) {
                elevators[i].floor++;
            } else {
                elevators[i].floor--;
            }
        }

        // Check for passenger requests
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (passengers[i].waiting_time == 0) {
                // Find available elevator
                for (int j = 0; j < MAX_FLOORS; j++) {
                    if (elevators[j].passengers < ELEVATOR_CAPACITY) {
                        // Add passenger to elevator
                        elevators[j].passengers++;
                        passengers[i].passengers = 0;
                        break;
                    }
                }
            }
        }

        // Update passenger waiting times
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (passengers[i].waiting_time > 0) {
                passengers[i].waiting_time--;
            }
        }
    }

    // Print final elevator and passenger positions
    for (int i = 0; i < MAX_FLOORS; i++) {
        printf("Elevator %d: %d passengers, at floor %d\n", i, elevators[i].passengers, elevators[i].floor);
    }
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        printf("Passenger %d: waiting %d seconds\n", i, passengers[i].waiting_time);
    }

    return 0;
}