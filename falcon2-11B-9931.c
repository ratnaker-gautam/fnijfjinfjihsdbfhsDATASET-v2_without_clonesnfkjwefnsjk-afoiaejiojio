//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 5
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    int passengers;
} Passenger;

int main() {
    // Initialize the elevator
    Passenger elevator[MAX_FLOORS];
    for (int i = 0; i < MAX_FLOORS; i++) {
        elevator[i].floor = i;
        elevator[i].passengers = 0;
    }

    // Simulate elevator movements
    for (int j = 0; j < 1000; j++) {
        // Generate random floors and passengers
        srand(time(0));
        int randomFloor = rand() % MAX_FLOORS;
        int randomPassengers = rand() % MAX_PASSENGERS;

        // Move elevator to random floor
        elevator[randomFloor].floor = randomFloor;

        // Add passengers to the elevator
        for (int i = 0; i < randomPassengers; i++) {
            elevator[randomFloor].passengers++;
        }

        // Process passengers in the elevator
        for (int i = 0; i < MAX_FLOORS; i++) {
            if (elevator[i].passengers > 0) {
                // Move passengers to their desired floors
                int targetFloor = rand() % MAX_FLOORS;
                while (targetFloor == elevator[i].floor) {
                    targetFloor = rand() % MAX_FLOORS;
                }
                elevator[targetFloor].passengers++;
                elevator[i].passengers--;
            }
        }
    }

    // Print the final state of the elevator
    for (int i = 0; i < MAX_FLOORS; i++) {
        printf("Floor %d: %d passengers\n", i, elevator[i].passengers);
    }

    return 0;
}