//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAGS_PER_DESTINATION 10

typedef struct {
    int destination;
    int weight;
} Bag;

Bag bags[NUM_BAGS];
int numBags;
int numDestinations;
int maxBagsPerDestination;

void initialize() {
    srand(time(NULL));
    numBags = NUM_BAGS;
    numDestinations = NUM_DESTINATIONS;
    maxBagsPerDestination = MAX_BAGS_PER_DESTINATION;

    for (int i = 0; i < numBags; i++) {
        bags[i].destination = rand() % numDestinations;
        bags[i].weight = rand() % 100;
    }
}

void printBags() {
    printf("Bags:\n");
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Destination %d, Weight %d\n", i, bags[i].destination, bags[i].weight);
    }
}

void sortBags() {
    for (int i = 0; i < numBags; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags() {
    printf("Distributing bags...\n");
    int bagsPerDestination[NUM_DESTINATIONS] = {0};

    for (int i = 0; i < numBags; i++) {
        bagsPerDestination[bags[i].destination]++;
    }

    for (int i = 0; i < numDestinations; i++) {
        printf("Destination %d has %d bags\n", i, bagsPerDestination[i]);
    }
}

int main() {
    initialize();
    printBags();
    sortBags();
    distributeBags();

    return 0;
}