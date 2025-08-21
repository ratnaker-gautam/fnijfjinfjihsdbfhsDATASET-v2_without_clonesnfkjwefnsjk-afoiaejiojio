//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 5
#define MAX_PASSENGERS 20

typedef struct {
    int id;
    int current_floor;
    int destination_floor;
    int direction; // 1 for up, -1 for down
} elevator;

typedef struct {
    int id;
    int floor;
    int destination_floor;
} passenger;

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create elevators
    elevator elevators[MAX_ELEVATORS];
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].id = i;
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = -1;
        elevators[i].direction = 1;
    }

    // Create passengers
    passenger passengers[MAX_PASSENGERS];
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].id = i;
        passengers[i].floor = rand() % MAX_FLOORS;
        passengers[i].destination_floor = rand() % MAX_FLOORS;
    }

    // Simulation loop
    while (1) {
        // Check for passengers waiting on each floor
        for (int i = 0; i < MAX_FLOORS; i++) {
            // Check if any elevator is on the current floor
            int elevator_index = -1;
            for (int j = 0; j < MAX_ELEVATORS; j++) {
                if (elevators[j].current_floor == i) {
                    elevator_index = j;
                    break;
                }
            }

            // If no elevator is on the current floor, check if any passenger is waiting
            if (elevator_index == -1) {
                for (int j = 0; j < MAX_PASSENGERS; j++) {
                    if (passengers[j].floor == i && passengers[j].destination_floor != -1) {
                        // Found a passenger waiting, assign them to an elevator
                        elevators[elevator_index].destination_floor = passengers[j].destination_floor;
                        passengers[j].destination_floor = -1;
                        break;
                    }
                }
            }
        }

        // Move elevators
        for (int i = 0; i < MAX_ELEVATORS; i++) {
            if (elevators[i].destination_floor != -1) {
                // Elevator is moving
                if (elevators[i].current_floor < elevators[i].destination_floor) {
                    // Elevator is moving up
                    elevators[i].current_floor++;
                } else if (elevators[i].current_floor > elevators[i].destination_floor) {
                    // Elevator is moving down
                    elevators[i].current_floor--;
                } else {
                    // Elevator has reached its destination
                    elevators[i].destination_floor = -1;
                }
            } else {
                // Elevator is idle, check if there are any passengers waiting on the current floor
                for (int j = 0; j < MAX_PASSENGERS; j++) {
                    if (passengers[j].floor == elevators[i].current_floor && passengers[j].destination_floor != -1) {
                        // Found a passenger waiting, assign them to the elevator
                        elevators[i].destination_floor = passengers[j].destination_floor;
                        passengers[j].destination_floor = -1;
                        break;
                    }
                }
            }
        }

        // Print the state of the elevators and passengers
        printf("Elevators:\n");
        for (int i = 0; i < MAX_ELEVATORS; i++) {
            printf("Elevator %d: current floor %d, destination floor %d\n", elevators[i].id, elevators[i].current_floor, elevators[i].destination_floor);
        }

        printf("Passengers:\n");
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            printf("Passenger %d: floor %d, destination floor %d\n", passengers[i].id, passengers[i].floor, passengers[i].destination_floor);
        }

        // Sleep for a bit to simulate time passing
        sleep(1);
    }

    return 0;
}