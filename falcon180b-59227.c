//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_DESTINATIONS 10
#define NUM_DELAYS 10

enum {
    ORIGIN = 0,
    DESTINATION
};

enum {
    ON_TIME = 0,
    DELAYED
};

struct {
    int id;
    int origin;
    int destination;
    int status;
} bags[NUM_BAGS];

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].origin = ORIGIN;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].status = ON_TIME;
    }

    int num_delays = rand() % NUM_DELAYS;

    for (int i = 0; i < num_delays; i++) {
        int bag_id = rand() % NUM_BAGS;
        bags[bag_id].status = DELAYED;
    }

    printf("Simulation started with %d bags\n", NUM_BAGS);
    printf("Number of delays: %d\n", num_delays);

    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Origin - %s, Destination - %s, Status - %s\n",
               bags[i].id,
               bags[i].origin == ORIGIN? "Origin" : "Destination",
               bags[i].destination,
               bags[i].status == ON_TIME? "On-time" : "Delayed");
    }

    return 0;
}