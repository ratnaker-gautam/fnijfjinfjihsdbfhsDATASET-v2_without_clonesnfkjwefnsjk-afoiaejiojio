//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 10
#define NUM_CAROUSELS 5
#define NUM_PLANES 3
#define NUM_DESTINATIONS 7

typedef struct {
    int id;
    char destination;
} Bag;

typedef struct {
    int numBags;
    Bag bags[NUM_BAGS];
} Carousel;

void generateBags(Carousel *carousel) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        carousel->bags[i].id = i + 1;
        carousel->bags[i].destination = 'A' + (i % NUM_DESTINATIONS);
    }
    carousel->numBags = NUM_BAGS;
}

void printBag(Bag bag) {
    printf("Bag %d going to %c\n", bag.id, bag.destination);
}

void printCarousel(Carousel carousel) {
    int i;
    for (i = 0; i < carousel.numBags; i++) {
        printBag(carousel.bags[i]);
    }
}

void moveBags(Carousel *src, Carousel *dest) {
    int i;
    for (i = 0; i < src->numBags; i++) {
        dest->bags[dest->numBags] = src->bags[i];
        dest->numBags++;
        src->numBags--;
    }
}

int main() {
    srand(time(NULL));
    Carousel carousels[NUM_CAROUSELS];
    int i;
    for (i = 0; i < NUM_CAROUSELS; i++) {
        generateBags(&carousels[i]);
    }

    int numPlanes = rand() % NUM_PLANES + 1;
    printf("Number of planes: %d\n", numPlanes);

    int planes[numPlanes];
    for (i = 0; i < numPlanes; i++) {
        planes[i] = i + 1;
    }

    int numBagsMoved = 0;
    while (numBagsMoved < NUM_BAGS * numPlanes) {
        int src = rand() % NUM_CAROUSELS;
        int dest = rand() % NUM_CAROUSELS;
        while (dest == src) {
            dest = rand() % NUM_CAROUSELS;
        }
        moveBags(&carousels[src], &carousels[dest]);
        numBagsMoved += carousels[src].numBags;
    }

    printf("Baggage handling complete!\n");

    return 0;
}