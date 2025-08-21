//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 4
#define CAROUSEL_SIZE 20

typedef struct {
    int id;
    char destination[20];
    int carousel;
} Bag;

void initializeBags(Bag bags[NUM_BAGS]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "Destination %d", i + 1);
        bags[i].carousel = -1;
    }
}

void printBag(const Bag *bag) {
    printf("Bag %d is destined for %s and is currently on carousel %d.\n", bag->id, bag->destination, bag->carousel);
}

void simulateBaggageHandling(Bag bags[NUM_BAGS], int numCarousels, int numBags) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < numBags; i++) {
        bags[i].carousel = rand() % numCarousels;
    }

    printf("Simulating baggage handling...\n");
    for (i = 0; i < numCarousels; i++) {
        printf("Carousel %d is currently holding:\n", i + 1);
        for (j = 0; j < CAROUSEL_SIZE; j++) {
            if (bags[(i * CAROUSEL_SIZE) + j].carousel == i) {
                printBag(&bags[(i * CAROUSEL_SIZE) + j]);
            }
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    initializeBags(bags);
    simulateBaggageHandling(bags, NUM_CAROUSELS, NUM_BAGS);
    return 0;
}