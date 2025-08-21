//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_DESTINATIONS 10
#define MAX_BAG_SIZE 50
#define MIN_BAG_SIZE 10

typedef struct {
    int id;
    int size;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;
int numDestinations = NUM_DESTINATIONS;
int maxBagSize = MAX_BAG_SIZE;
int minBagSize = MIN_BAG_SIZE;

void generateBag(int id) {
    bags[id].id = id;
    bags[id].size = rand() % (maxBagSize - minBagSize + 1) + minBagSize;
    bags[id].destination = rand() % numDestinations;
}

void printBag(int id) {
    printf("Bag %d: Size %d, Destination %d\n", bags[id].id, bags[id].size, bags[id].destination);
}

void sortBags(int start, int end) {
    int i, j;
    Bag temp;
    for (i = start; i < end; i++) {
        for (j = i + 1; j < end; j++) {
            if (bags[i].destination > bags[j].destination) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void loadBag(int id, int size, int destination) {
    bags[id].size = size;
    bags[id].destination = destination;
}

void unloadBag(int id) {
    printf("Bag %d unloaded at destination %d\n", id, bags[id].destination);
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        generateBag(i);
    }
    printf("Initial bags:\n");
    for (i = 0; i < NUM_BAGS; i++) {
        printBag(i);
    }
    sortBags(0, NUM_BAGS - 1);
    printf("\nSorted bags:\n");
    for (i = 0; i < NUM_BAGS; i++) {
        printBag(i);
    }
    return 0;
}