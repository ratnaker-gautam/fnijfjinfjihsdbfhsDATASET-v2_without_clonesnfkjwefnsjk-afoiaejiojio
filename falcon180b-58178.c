//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 10

typedef struct {
    int carousel;
    int position;
} Bag;

void initializeBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = 0;
    }
}

void printBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d is on carousel %d at position %d\n", i, bags[i].carousel, bags[i].position);
    }
}

void moveBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        if (bags[i].position < BAG_SIZE - 1) {
            bags[i].position++;
        } else {
            bags[i].position = 0;
            bags[i].carousel = rand() % NUM_CAROUSELS;
        }
    }
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    initializeBags(bags, NUM_BAGS);

    int numIterations = 10;

    for (int i = 0; i < numIterations; i++) {
        printf("Iteration %d:\n", i);
        printBags(bags, NUM_BAGS);
        moveBags(bags, NUM_BAGS);
    }

    return 0;
}