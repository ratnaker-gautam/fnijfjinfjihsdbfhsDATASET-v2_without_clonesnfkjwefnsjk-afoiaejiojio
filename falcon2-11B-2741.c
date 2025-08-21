//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSENGERS 100
#define FLOOR_COUNT 10

struct passenger {
    int floor;
    int arrived;
    int current_floor;
};

int main() {
    struct passenger passengers[MAX_PASSENGERS];
    int i, j, k;
    int current_floor = 0;

    srand(time(NULL)); // initialize random seed for passenger floor assignments

    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].floor = rand() % (FLOOR_COUNT + 1);
        passengers[i].arrived = 0;
        passengers[i].current_floor = passengers[i].floor;
    }

    while (current_floor < FLOOR_COUNT) {
        printf("Current floor: %d\n", current_floor);

        // print current passengers
        for (i = 0; i < MAX_PASSENGERS; i++) {
            if (passengers[i].arrived) {
                printf("Passenger %d arrived on floor %d\n", i + 1, passengers[i].current_floor);
            }
        }

        // move passengers to next floor
        for (i = 0; i < MAX_PASSENGERS; i++) {
            if (!passengers[i].arrived) {
                passengers[i].current_floor++;
                if (passengers[i].current_floor == FLOOR_COUNT) {
                    passengers[i].current_floor = 0;
                    passengers[i].arrived = 1;
                }
            }
        }

        // increment floor number
        current_floor++;
    }

    return 0;
}