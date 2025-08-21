//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_BAG_WEIGHT 50
#define BAG_TYPES 3

typedef struct {
    int weight;
    int value;
    int fragility;
    int destination;
} Bag;

Bag bags[MAX_BAGS];
int numBags;
int numBins[BAG_TYPES];

void generateBags() {
    srand(time(NULL));
    numBags = rand() % MAX_BAGS + 1;
    for (int i = 0; i < numBags; i++) {
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
        bags[i].value = rand() % 1000;
        bags[i].fragility = rand() % 10;
        bags[i].destination = rand() % BAG_TYPES;
    }
}

void sortBags() {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags() {
    for (int i = 0; i < numBags; i++) {
        numBins[bags[i].destination]++;
    }
}

int main() {
    generateBags();
    sortBags();
    distributeBags();

    printf("Number of bags: %d\n", numBags);
    for (int i = 0; i < BAG_TYPES; i++) {
        printf("Number of bags in bin %d: %d\n", i + 1, numBins[i]);
    }

    return 0;
}