//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTS 10

typedef struct {
    int dest;
    int time_stamp;
} Bag;

Bag bags[NUM_BAGS];
int dests[NUM_DESTS];

void init() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].dest = rand() % NUM_DESTS;
        bags[i].time_stamp = 0;
    }

    for (int i = 0; i < NUM_DESTS; i++) {
        dests[i] = 0;
    }
}

void print_dests() {
    for (int i = 0; i < NUM_DESTS; i++) {
        printf("%d: %d bags\n", i, dests[i]);
    }
}

void process_bag(Bag* bag) {
    bag->time_stamp++;

    if (bag->time_stamp >= 10) {
        printf("Bag %d lost!\n", bag->dest);
        return;
    }

    int dest = bag->dest;
    dests[dest]++;

    printf("Bag %d delivered to destination %d after %d time units.\n", bag->dest, dest, bag->time_stamp);
}

int main() {
    init();

    int num_processed = 0;

    while (num_processed < NUM_BAGS) {
        int bag_index = rand() % NUM_BAGS;

        if (bags[bag_index].time_stamp == 0) {
            process_bag(&bags[bag_index]);
            num_processed++;
        }
    }

    print_dests();

    return 0;
}