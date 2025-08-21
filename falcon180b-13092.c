//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_DESTINATIONS 10
#define MAX_BAGS_PER_DESTINATION 50

int main() {
    srand(time(NULL));
    int bags[NUM_BAGS];
    int destinations[NUM_DESTINATIONS];
    int num_bags_per_destination[NUM_DESTINATIONS];
    int i, j, k;

    // initialize bags
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i] = i + 1;
    }

    // initialize destinations
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = i + 1;
    }

    // assign bags to destinations
    for (i = 0; i < NUM_BAGS; i++) {
        k = rand() % NUM_DESTINATIONS;
        num_bags_per_destination[k]++;
        if (num_bags_per_destination[k] > MAX_BAGS_PER_DESTINATION) {
            k = (k + 1) % NUM_DESTINATIONS;
        }
        destinations[k] = bags[i];
    }

    // print results
    printf("Bags:\n");
    for (i = 0; i < NUM_BAGS; i++) {
        printf("%d -> %d\n", bags[i], destinations[i]);
    }

    printf("\nDestinations:\n");
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        printf("%d: ", destinations[i]);
        for (j = 0; j < num_bags_per_destination[i]; j++) {
            printf("%d ", destinations[i]);
        }
        printf("\n");
    }

    return 0;
}