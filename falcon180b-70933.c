//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define MAX_BAGS_PER_CAROUSEL 25

typedef struct {
    int id;
    char destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;
int numBagsPerCarousel[NUM_CAROUSELS] = {0};

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + rand() % 26;
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
    numBags = NUM_BAGS;
}

void printBagInfo(Bag bag) {
    printf("ID: %d, Destination: %c, Carousel: %d\n", bag.id, bag.destination, bag.carousel);
}

void sortBagsByCarousel() {
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        numBagsPerCarousel[i] = 0;
    }

    for (int i = 0; i < numBags; i++) {
        numBagsPerCarousel[bags[i].carousel]++;
    }

    int bagIndex = 0;
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        for (int j = 0; j < numBagsPerCarousel[i]; j++) {
            bags[bagIndex] = bags[i * MAX_BAGS_PER_CAROUSEL + j];
            bagIndex++;
        }
    }
}

int main() {
    generateBags();
    printf("Unsorted bags:\n");
    for (int i = 0; i < numBags; i++) {
        printBagInfo(bags[i]);
    }

    sortBagsByCarousel();
    printf("\nSorted bags:\n");
    for (int i = 0; i < numBags; i++) {
        printBagInfo(bags[i]);
    }

    return 0;
}