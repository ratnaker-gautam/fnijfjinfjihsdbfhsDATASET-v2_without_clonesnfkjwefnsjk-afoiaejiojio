//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 5
#define MAX_BAGS_PER_DEST 20

typedef struct {
    int destination;
    int bag_count;
} Destination;

Destination destinations[NUM_DESTINATIONS];
int bags[NUM_BAGS];

void init_destinations() {
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i].destination = i + 1;
        destinations[i].bag_count = 0;
    }
}

void init_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i] = i + 1;
    }
}

void sort_bags_by_destination() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int dest = bags[i] % NUM_DESTINATIONS;
        int j = i - 1;
        while (j >= 0 && bags[j] % NUM_DESTINATIONS > dest) {
            bags[j + 1] = bags[j];
            j--;
        }
        bags[j + 1] = bags[i];
    }
}

void distribute_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int dest = bags[i] % NUM_DESTINATIONS;
        if (destinations[dest].bag_count < MAX_BAGS_PER_DEST) {
            destinations[dest].bag_count++;
        } else {
            printf("Bag %d could not be delivered to destination %d\n", bags[i], dest);
        }
    }
}

int main() {
    srand(time(NULL));

    init_destinations();
    init_bags();

    sort_bags_by_destination();

    distribute_bags();

    return 0;
}