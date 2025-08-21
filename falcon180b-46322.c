//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define WAIT_TIME (rand() % 10)

typedef struct {
    int flight;
    int carousel;
} Bag;

void initBags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].flight = rand() % 100;
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void printBag(Bag bag) {
    printf("Flight %d, Carousel %d\n", bag.flight, bag.carousel);
}

void moveBag(Bag bags[], int from, int to) {
    Bag temp;
    temp = bags[from];
    bags[from] = bags[to];
    bags[to] = temp;
}

int main() {
    Bag bags[NUM_BAGS];
    initBags(bags);

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: ", i + 1);
        printBag(bags[i]);
    }

    int numMoves = 0;
    while (numMoves < NUM_BAGS) {
        int from = rand() % NUM_BAGS;
        int to = rand() % NUM_BAGS;

        if (bags[from].carousel!= bags[to].carousel) {
            moveBag(bags, from, to);
            numMoves++;
        }
    }

    printf("\nAfter %d moves:\n", numMoves);

    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: ", i + 1);
        printBag(bags[i]);
    }

    return 0;
}