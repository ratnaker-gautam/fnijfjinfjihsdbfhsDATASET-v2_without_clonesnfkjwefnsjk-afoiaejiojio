//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAGS_PER_CAROUSEL 20
#define MAX_DESTINATIONS_PER_BAG 2

typedef struct {
    int id;
    int destination1;
    int destination2;
} Bag;

typedef struct {
    Bag bags[MAX_BAGS_PER_CAROUSEL];
    int numBags;
} Carousel;

Carousel carousels[NUM_DESTINATIONS];

void initializeCarousels() {
    int i, j;
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        carousels[i].numBags = 0;
    }
}

void addBagToCarousel(int carouselId, Bag bag) {
    if (carousels[carouselId].numBags < MAX_BAGS_PER_CAROUSEL) {
        carousels[carouselId].bags[carousels[carouselId].numBags++] = bag;
    } else {
        printf("Carousel %d is full.\n", carouselId);
    }
}

void distributeBags() {
    int i, j, k;
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        for (j = 0; j < carousels[i].numBags; j++) {
            Bag bag = carousels[i].bags[j];
            for (k = 0; k < MAX_DESTINATIONS_PER_BAG; k++) {
                if (bag.destination1 == i || bag.destination2 == i) {
                    break;
                }
            }
            if (k == MAX_DESTINATIONS_PER_BAG) {
                printf("Bag %d does not belong to carousel %d.\n", bag.id, i);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initializeCarousels();

    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        Bag bag;
        bag.id = i + 1;
        bag.destination1 = rand() % NUM_DESTINATIONS;
        bag.destination2 = rand() % NUM_DESTINATIONS;
        while (bag.destination1 == bag.destination2) {
            bag.destination2 = rand() % NUM_DESTINATIONS;
        }
        addBagToCarousel(bag.destination1, bag);
        addBagToCarousel(bag.destination2, bag);
    }

    distributeBags();

    return 0;
}