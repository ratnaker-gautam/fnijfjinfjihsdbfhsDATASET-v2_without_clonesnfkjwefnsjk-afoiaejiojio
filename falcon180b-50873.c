//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 50
#define NUM_DESTINATIONS 10
#define MAX_BAG_SIZE 20

struct Bag {
    int size;
    int destination;
};

void generateBags(struct Bag bags[], int numBags) {
    srand(time(NULL));
    for (int i = 0; i < numBags; i++) {
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
    }
}

void sortBags(struct Bag bags[], int numBags, int (*compare)(const void *, const void *)) {
    qsort(bags, numBags, sizeof(struct Bag), compare);
}

int compareBagsBySize(const void *a, const void *b) {
    struct Bag bagA = *(struct Bag *)a;
    struct Bag bagB = *(struct Bag *)b;

    if (bagA.size > bagB.size) {
        return 1;
    } else if (bagA.size < bagB.size) {
        return -1;
    } else {
        return 0;
    }
}

int compareBagsByDestination(const void *a, const void *b) {
    struct Bag bagA = *(struct Bag *)a;
    struct Bag bagB = *(struct Bag *)b;

    if (bagA.destination > bagB.destination) {
        return 1;
    } else if (bagA.destination < bagB.destination) {
        return -1;
    } else {
        return 0;
    }
}

void printBags(struct Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Size %d, Destination %d\n", i + 1, bags[i].size, bags[i].destination);
    }
}

int main() {
    struct Bag bags[NUM_BAGS];
    generateBags(bags, NUM_BAGS);
    sortBags(bags, NUM_BAGS, compareBagsBySize);
    printBags(bags, NUM_BAGS);

    return 0;
}