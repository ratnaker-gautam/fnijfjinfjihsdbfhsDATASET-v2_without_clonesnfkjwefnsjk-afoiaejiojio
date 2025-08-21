//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_SIZE 50
#define BAG_WEIGHT_LIMIT 30

typedef struct {
    int id;
    int weight;
    int destination;
} Bag;

void generateBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % BAG_WEIGHT_LIMIT + 1;
        bags[i].destination = rand() % 3 + 1;
    }
}

void printBag(Bag bag) {
    printf("Bag ID: %d, Weight: %d kg, Destination: %d\n", bag.id, bag.weight, bag.destination);
}

void sortBags(Bag bags[], int numBags, int (*compar)(const void *, const void *)) {
    qsort(bags, numBags, sizeof(Bag), compar);
}

int compareBagsByWeight(const void *a, const void *b) {
    Bag bagA = *(Bag *)a;
    Bag bagB = *(Bag *)b;

    if (bagA.weight > bagB.weight) {
        return 1;
    } else if (bagA.weight < bagB.weight) {
        return -1;
    } else {
        return 0;
    }
}

int compareBagsByDestination(const void *a, const void *b) {
    Bag bagA = *(Bag *)a;
    Bag bagB = *(Bag *)b;

    if (bagA.destination > bagB.destination) {
        return 1;
    } else if (bagA.destination < bagB.destination) {
        return -1;
    } else {
        return 0;
    }
}

void simulateBaggageHandling(Bag bags[], int numBags) {
    srand(time(NULL));
    generateBags(bags);

    printf("Unsorted Bags:\n");
    for (int i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }

    sortBags(bags, numBags, compareBagsByWeight);
    printf("\nSorted by Weight:\n");
    for (int i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }

    sortBags(bags, numBags, compareBagsByDestination);
    printf("\nSorted by Destination:\n");
    for (int i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    simulateBaggageHandling(bags, NUM_BAGS);

    return 0;
}