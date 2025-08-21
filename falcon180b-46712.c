//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100

struct Bag {
    int id;
    char destination;
    int weight;
};

void generateBags(struct Bag *bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + (rand() % 26);
        bags[i].weight = rand() % 50 + 1;
    }
}

void printBag(struct Bag bag) {
    printf("Bag %d, Destination: %c, Weight: %d kg\n", bag.id, bag.destination, bag.weight);
}

void sortBags(struct Bag *bags, int n, char (*compare)(const void *, const void *)) {
    qsort(bags, n, sizeof(struct Bag), compare);
}

int compareWeight(const void *a, const void *b) {
    struct Bag bagA = *(struct Bag *)a;
    struct Bag bagB = *(struct Bag *)b;

    if (bagA.weight > bagB.weight) {
        return 1;
    } else if (bagA.weight < bagB.weight) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));

    struct Bag bags[NUM_BAGS];
    generateBags(bags);

    printf("Unsorted Bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    sortBags(bags, NUM_BAGS, compareWeight);

    printf("\nSorted by Weight:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    return 0;
}