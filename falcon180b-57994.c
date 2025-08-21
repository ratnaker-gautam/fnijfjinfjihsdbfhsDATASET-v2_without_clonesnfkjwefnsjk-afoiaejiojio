//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_BAG_SIZE 50
#define NUM_CAROUSELS 4

typedef struct {
    int id;
    int size;
    int destination;
    int carousel;
} Bag;

Bag bags[MAX_BAGS];
int numBags = 0;

void generateBag(int id, int size, int destination, int carousel) {
    bags[numBags].id = id;
    bags[numBags].size = size;
    bags[numBags].destination = destination;
    bags[numBags].carousel = carousel;
    numBags++;
}

void displayBag(int i) {
    printf("ID: %d\n", bags[i].id);
    printf("Size: %d\n", bags[i].size);
    printf("Destination: %d\n", bags[i].destination);
    printf("Carousel: %d\n", bags[i].carousel);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_BAGS; i++) {
        generateBag(i+1, rand() % MAX_BAG_SIZE + 1, rand() % NUM_CAROUSELS + 1, rand() % NUM_CAROUSELS + 1);
    }

    int numTransfers = 0;

    for (int i = 0; i < numBags; i++) {
        int currentCarousel = bags[i].carousel;
        int destinationCarousel = bags[i].destination;

        while (currentCarousel!= destinationCarousel) {
            currentCarousel = (currentCarousel + 1) % NUM_CAROUSELS;
            numTransfers++;
        }

        bags[i].carousel = destinationCarousel;
    }

    printf("Total number of bags: %d\n", numBags);
    printf("Total number of transfers: %d\n", numTransfers);

    for (int i = 0; i < numBags; i++) {
        displayBag(i);
    }

    return 0;
}