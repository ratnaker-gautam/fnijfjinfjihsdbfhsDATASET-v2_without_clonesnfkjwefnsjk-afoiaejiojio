//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 5

typedef struct {
    int floor;
    int up;
    int down;
} Elevator;

typedef struct {
    int floor;
    int goal;
} Passenger;

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the elevators
    Elevator elevators[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].up = 0;
        elevators[i].down = 0;
    }

    // Create the passengers
    Passenger passengers[MAX_PASSENGERS];
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].goal = rand() % NUM_FLOORS;
        while (passengers[i].goal == passengers[i].floor) {
            passengers[i].goal = rand() % NUM_FLOORS;
        }
    }

    // Simulate the elevator system
    int time = 0;
    while (time < 100) {
        // Move the elevators
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].up > 0) {
                elevators[i].floor++;
                elevators[i].up--;
            } else if (elevators[i].down > 0) {
                elevators[i].floor--;
                elevators[i].down--;
            }
        }

        // Load and unload passengers
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            // Unload passengers
            for (int j = 0; j < MAX_PASSENGERS; j++) {
                if (passengers[j].goal == elevators[i].floor) {
                    printf("Passenger %d exits the elevator on floor %d.\n", j, passengers[j].goal);
                    passengers[j].floor = -1;
                }
            }

            // Load passengers
            for (int j = 0; j < MAX_PASSENGERS; j++) {
                if (passengers[j].floor == elevators[i].floor && passengers[j].floor != -1) {
                    printf("Passenger %d enters the elevator on floor %d.\n", j, passengers[j].floor);
                    elevators[i].up += (passengers[j].goal > passengers[j].floor);
                    elevators[i].down += (passengers[j].goal < passengers[j].floor);
                    passengers[j].floor = -1;
                }
            }
        }

        // Print the elevator status
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d is on floor %d.\n", i, elevators[i].floor);
        }

        // Increment the time
        time++;
    }

    return 0;
}