//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

int main() {
    srand(time(NULL)); // seed random number generator

    int floors[MAX_FLOORS], passengers[MAX_PASSENGERS];
    int n, i, floor, stop;

    printf("Welcome to the C Elevator Simulation!\n");

    // initialize floors and passengers
    for (i = 0; i < MAX_FLOORS; i++) {
        floors[i] = rand() % MAX_FLOORS;
    }
    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i] = rand() % MAX_FLOORS;
    }

    // simulate elevator movement
    printf("Elevator starts at floor 0 with %d passengers:\n", passengers[0]);
    for (n = 1; n < MAX_FLOORS; n++) {
        floor = floors[rand() % MAX_FLOORS];
        stop = (rand() % 2 == 0)? 0 : floor;
        printf("Passengers on floor %d:\n", stop);
        for (i = 0; i < MAX_PASSENGERS; i++) {
            if (passengers[i] == floor) {
                printf("  Passenger %d goes to floor %d.\n", i + 1, stop);
                passengers[i] = stop;
            }
        }
        printf("New passengers arrive:\n");
        for (i = 0; i < MAX_PASSENGERS; i++) {
            passengers[i] = rand() % MAX_FLOORS;
            if (passengers[i] == stop) {
                printf("  Passenger %d arrives at floor %d.\n", i + 1, stop);
            }
        }
        printf("Elevator moves to floor %d.\n", floor);
    }

    printf("Elevator stops at floor %d with %d passengers:\n", MAX_FLOORS, passengers[0]);

    return 0;
}