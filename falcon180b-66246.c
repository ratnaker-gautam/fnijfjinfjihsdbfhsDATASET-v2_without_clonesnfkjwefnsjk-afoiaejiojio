//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 50
#define CAROUSEL_SIZE 500
#define BAG_WEIGHT_LIMIT 30

typedef struct {
    int weight;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initializeBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % BAG_WEIGHT_LIMIT + 1;
        bags[i].destination = rand() % NUM_CAROUSELS;
    }
}

void initializeCarousels() {
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void printCarousel(int carousel) {
    printf("Carousel %d:\t", carousel);
    for (int i = 0; i < CAROUSEL_SIZE; i++) {
        if (carousels[carousel] & (1 << i)) {
            printf("Bag %d\t", i + 1);
        } else {
            printf("\t");
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    initializeBags();
    initializeCarousels();

    int numBagsOnCarousel = 0;
    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel = bags[i].destination;
        if (numBagsOnCarousel < CAROUSEL_SIZE) {
            carousels[carousel] |= (1 << numBagsOnCarousel);
            numBagsOnCarousel++;
        } else {
            printf("Bag %d cannot fit on carousel %d.\n", i + 1, carousel + 1);
        }
    }

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printCarousel(i);
    }

    return 0;
}