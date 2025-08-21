//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_SIZE 50

typedef struct {
    int destination;
    int size;
} Bag;

Bag bags[NUM_BAGS];

void generate_bags() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].size = rand() % MAX_BAG_SIZE;
        printf("Bag %d has destination %d and size %d\n", i, bags[i].destination, bags[i].size);
    }
}

void sort_bags(int (*compare)(const void *, const void *)) {
    qsort(bags, NUM_BAGS, sizeof(Bag), compare);
}

int compare_destinations(const void *a, const void *b) {
    return ((Bag *)a)->destination - ((Bag *)b)->destination;
}

int compare_sizes(const void *a, const void *b) {
    return ((Bag *)b)->size - ((Bag *)a)->size;
}

int main() {
    generate_bags();
    printf("Bags before sorting:\n");
    sort_bags(compare_destinations);
    printf("Bags sorted by destination:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d has destination %d and size %d\n", i, bags[i].destination, bags[i].size);
    }
    sort_bags(compare_sizes);
    printf("\nBags sorted by size:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d has destination %d and size %d\n", i, bags[i].destination, bags[i].size);
    }
    return 0;
}