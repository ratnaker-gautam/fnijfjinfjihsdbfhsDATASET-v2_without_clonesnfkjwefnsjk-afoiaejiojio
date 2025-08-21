//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 10

typedef struct {
    int id;
    int carousel;
    int destination;
} Bag;

void generateBags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }
}

void printBag(const Bag *bag) {
    printf("Bag %d: Destination %d\n", bag->id, bag->destination);
}

void sortBags(Bag bags[NUM_BAGS], int numBags) {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags(Bag bags[NUM_BAGS]) {
    int numBags = NUM_BAGS;
    while (numBags > 0) {
        int maxDest = 0;
        for (int i = 0; i < NUM_CAROUSELS; i++) {
            if (bags[i].destination > maxDest) {
                maxDest = bags[i].destination;
            }
        }
        for (int i = 0; i < NUM_CAROUSELS; i++) {
            if (bags[i].destination == maxDest) {
                bags[i].carousel = maxDest;
                numBags--;
            }
        }
    }
}

void simulateBaggageHandling(Bag bags[NUM_BAGS]) {
    srand(time(NULL));
    generateBags(bags);
    printf("Unsorted bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(&bags[i]);
    }
    sortBags(bags, NUM_BAGS);
    printf("\nSorted bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(&bags[i]);
    }
    distributeBags(bags);
    printf("\nDistributed bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(&bags[i]);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    simulateBaggageHandling(bags);
    return 0;
}