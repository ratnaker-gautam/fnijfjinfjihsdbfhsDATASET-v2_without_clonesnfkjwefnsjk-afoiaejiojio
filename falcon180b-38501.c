//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 5
#define BAG_SIZE 50

typedef struct {
    int destination;
    int weight;
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % BAG_SIZE + 1;
    }
}

void sortBags(Bag bags[], int numBags, int (*compare)(const void *, const void *)) {
    qsort(bags, numBags, sizeof(Bag), compare);
}

int compareWeight(const void *a, const void *b) {
    Bag bagA = *(Bag *)a;
    Bag bagB = *(Bag *)b;

    if (bagA.weight > bagB.weight)
        return 1;
    else if (bagA.weight < bagB.weight)
        return -1;
    else
        return 0;
}

void printBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Destination %d, Weight %d\n", i + 1, bags[i].destination, bags[i].weight);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    printf("Unsorted Bags:\n");
    printBags(bags, NUM_BAGS);
    sortBags(bags, NUM_BAGS, compareWeight);
    printf("\nSorted by Weight:\n");
    printBags(bags, NUM_BAGS);

    return 0;
}