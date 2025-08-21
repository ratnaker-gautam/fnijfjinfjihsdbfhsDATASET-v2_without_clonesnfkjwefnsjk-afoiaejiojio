//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 10
#define NUM_CAROUSELS 3

typedef struct {
    int carousel;
    int destination;
} Bag;

void initBags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % NUM_CAROUSELS;
    }
}

void printBags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Carousel %d -> Destination %d\n", i, bags[i].carousel, bags[i].destination);
    }
}

void moveBags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel!= bags[i].destination) {
            printf("Moving bag %d from carousel %d to carousel %d\n", i, bags[i].carousel, bags[i].destination);
            bags[i].carousel = bags[i].destination;
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    initBags(bags);
    printf("Initial bag positions:\n");
    printBags(bags);

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        moveBags(bags);
        printf("Bag positions after %d moves:\n", i);
        printBags(bags);
        sleep(1);
    }

    return 0;
}