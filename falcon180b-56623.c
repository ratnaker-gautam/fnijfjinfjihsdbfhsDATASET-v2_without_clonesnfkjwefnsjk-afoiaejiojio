//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 50
#define NUM_CAROUSELS 5
#define NUM_DESTINATIONS 10

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    int carousels[NUM_CAROUSELS];
    int destinations[NUM_DESTINATIONS];

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].carousel = -1;
    }

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = -1;
    }

    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = -1;
    }

    int currentBag = 0;
    while (currentBag < NUM_BAGS) {
        int carousel = rand() % NUM_CAROUSELS;
        if (carousels[carousel] == -1) {
            carousels[carousel] = currentBag;
            currentBag++;
        }
    }

    int numBagsAtDestinations[NUM_DESTINATIONS] = {0};

    while (1) {
        system("clear");
        printf("Baggage Handling Simulation\n\n");

        for (int i = 0; i < NUM_DESTINATIONS; i++) {
            printf("Destination %d: %d bags\n", i + 1, numBagsAtDestinations[i]);
        }

        printf("\n");

        for (int i = 0; i < NUM_CAROUSELS; i++) {
            if (carousels[i]!= -1) {
                printf("Carousel %d: Bag %d -> Destination %d\n", i + 1, carousels[i], bags[carousels[i]].destination);
            }
        }

        printf("\n");
    }

    return 0;
}