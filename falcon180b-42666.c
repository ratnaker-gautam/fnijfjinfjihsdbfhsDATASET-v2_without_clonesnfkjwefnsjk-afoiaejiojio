//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 50

typedef struct {
    int id;
    int carousel;
    int destination;
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % NUM_CAROUSELS;
    }
}

void sortBags(Bag bags[], int numBags, int (*compare)(const void *, const void *)) {
    qsort(bags, numBags, sizeof(Bag), compare);
}

int compareBags(const void *a, const void *b) {
    Bag bagA = *(Bag *)a;
    Bag bagB = *(Bag *)b;

    if (bagA.destination < bagB.destination)
        return -1;
    else if (bagA.destination > bagB.destination)
        return 1;
    else
        return 0;
}

void printBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Carousel %d -> Carousel %d\n", bags[i].id, bags[i].carousel, bags[i].destination);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    sortBags(bags, NUM_BAGS, compareBags);
    printBags(bags, NUM_BAGS);

    return 0;
}