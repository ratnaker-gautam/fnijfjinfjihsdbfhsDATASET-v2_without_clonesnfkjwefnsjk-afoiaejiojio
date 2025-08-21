//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_ID 9999

typedef struct {
    int id;
    char destination;
} Bag;

Bag bags[NUM_BAGS];
char destinations[NUM_DESTINATIONS];

void initializeBags() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = rand() % MAX_BAG_ID;
        bags[i].destination = 'A' + i % NUM_DESTINATIONS;
    }
}

void printBag(Bag bag) {
    printf("Bag ID: %d, Destination: %c\n", bag.id, bag.destination);
}

void sortBags(Bag bags[], int size, char (*compare)(Bag, Bag)) {
    qsort(bags, size, sizeof(Bag), compare);
}

int compareBags(Bag a, Bag b) {
    return a.destination - b.destination;
}

void distributeBags(Bag bags[], int size, char (*distribute)(Bag)) {
    int i;
    for (i = 0; i < size; i++) {
        distribute(bags[i]);
    }
}

void distributeBag(Bag bag) {
    int index = bag.destination - 'A';
    printf("Distributing Bag %d to destination %c\n", bag.id, destinations[index]);
}

int main() {
    initializeBags();
    printf("Initial Bags:\n");
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }
    sortBags(bags, NUM_BAGS, compareBags);
    printf("\nSorted Bags by Destination:\n");
    for (i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }
    distributeBags(bags, NUM_BAGS, distributeBag);
    return 0;
}