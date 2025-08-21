//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 8

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d\n", bags[i].id, bags[i].destination);
    }
}

void sort_bags(int (*compare)(const void *, const void *)) {
    qsort(bags, NUM_BAGS, sizeof(Bag), compare);
}

int compare_destinations(const void *a, const void *b) {
    return ((Bag *)a)->destination - ((Bag *)b)->destination;
}

void distribute_bags() {
    int i, j;

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = carousels[bags[i].destination - 1];
        carousels[bags[i].destination - 1]++;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d has %d bags\n", i + 1, carousels[i]);
    }
}

int main() {
    initialize();
    print_bags();
    sort_bags(compare_destinations);
    distribute_bags();

    return 0;
}