//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_CAROUSELS 5
#define BAG_SIZE 50
#define MAX_BAGS_PER_CAROUSEL 10

typedef struct {
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;

void generateBags(void) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
    numBags = NUM_BAGS;
}

void printBags(void) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Destination %d, Carousel %d\n", i+1, bags[i].destination, bags[i].carousel);
    }
}

void sortBagsByDestination(void) {
    for (int i = 0; i < numBags-1; i++) {
        for (int j = i+1; j < numBags; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags(void) {
    int bagsPerCarousel[NUM_CAROUSELS] = {0};
    for (int i = 0; i < numBags; i++) {
        bagsPerCarousel[bags[i].carousel]++;
    }
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d has %d bags\n", i+1, bagsPerCarousel[i]);
    }
}

int main(void) {
    generateBags();
    printBags();
    sortBagsByDestination();
    distributeBags();
    return 0;
}