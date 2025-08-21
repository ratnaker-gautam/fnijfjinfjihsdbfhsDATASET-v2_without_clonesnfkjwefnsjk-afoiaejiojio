//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 3
#define BAG_SIZE 50

typedef struct {
    int carousel;
    int position;
    int destination;
} Bag;

void initializeBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = rand() % BAG_SIZE;
        bags[i].destination = rand() % NUM_CAROUSELS;
    }
}

void printBag(Bag bag) {
    printf("Bag %d is currently on carousel %d at position %d and its destination is carousel %d\n", bag.destination, bag.carousel, bag.position, bag.destination);
}

void moveBag(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        if (bags[i].carousel == bags[i].destination) {
            bags[i].position = (bags[i].position + 1) % BAG_SIZE;
        } else {
            bags[i].carousel = (bags[i].carousel + 1) % NUM_CAROUSELS;
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    initializeBags(bags, NUM_BAGS);

    int numIterations = 10;

    for (int i = 0; i < numIterations; i++) {
        printf("Iteration %d:\n", i + 1);
        for (int j = 0; j < NUM_BAGS; j++) {
            printBag(bags[j]);
        }
        moveBag(bags, NUM_BAGS);
    }

    return 0;
}