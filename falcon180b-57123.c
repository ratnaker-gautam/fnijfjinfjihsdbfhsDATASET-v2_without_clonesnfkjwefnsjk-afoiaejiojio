//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 10

typedef struct {
    int destination;
    int weight;
} Bag;

Bag bags[NUM_BAGS];
int destinationCounts[NUM_DESTINATIONS];

void initializeBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % BAG_SIZE;
        printf("Bag %d has a weight of %d and is destined for location %d.\n", i+1, bags[i].weight, bags[i].destination);
    }
}

void sortBagsByWeight() {
    for (int i = 0; i < NUM_BAGS-1; i++) {
        for (int j = i+1; j < NUM_BAGS; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        destinationCounts[bags[i].destination]++;
    }

    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        printf("There are %d bags destined for location %d.\n", destinationCounts[i], i+1);
    }
}

int main() {
    srand(time(NULL));
    initializeBags();
    sortBagsByWeight();
    distributeBags();

    return 0;
}