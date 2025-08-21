//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_PASSENGERS 5
#define MAX_WAIT_TIME 10

int main() {
    int floors[NUM_FLOORS];
    for (int i = 0; i < NUM_FLOORS; i++) {
        floors[i] = i;
    }

    int passengers[NUM_PASSENGERS];
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i] = rand() % NUM_FLOORS;
    }

    int current_floor = 0;
    int current_wait_time = 0;

    while (current_wait_time < MAX_WAIT_TIME) {
        for (int i = 0; i < NUM_PASSENGERS; i++) {
            if (passengers[i] == current_floor) {
                printf("Romeo %d is waiting on floor %d\n", i + 1, current_floor + 1);
            } else if (passengers[i] < current_floor) {
                printf("Juliet %d is going up to floor %d\n", i + 1, passengers[i] + 1);
            } else {
                printf("Juliet %d is going down to floor %d\n", i + 1, passengers[i] + 1);
            }
        }

        int direction = rand() % 2;
        if (direction == 0) {
            current_floor++;
        } else {
            current_floor--;
        }

        current_wait_time++;

        if (current_floor >= NUM_FLOORS) {
            current_floor = NUM_FLOORS - 1;
        } else if (current_floor < 0) {
            current_floor = 0;
        }
    }

    return 0;
}