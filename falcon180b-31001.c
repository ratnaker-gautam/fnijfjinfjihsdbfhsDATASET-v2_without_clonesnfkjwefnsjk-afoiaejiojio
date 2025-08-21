//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 50
#define CAROUSEL_SIZE 20

typedef struct {
    int baggageID;
    int carousel;
    int destination;
} Baggage;

Baggage bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].baggageID = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void baggageArrival() {
    int baggageID = rand() % NUM_BAGS + 1;
    int carousel = bags[baggageID - 1].carousel;
    int destination = bags[baggageID - 1].destination;

    printf("Baggage %d has arrived at carousel %d and is destined for carousel %d.\n", baggageID, carousel, destination);

    if (carousels[carousel] == CAROUSEL_SIZE) {
        printf("Carousel %d is full. Diverting baggage to carousel %d.\n", carousel, destination);
    } else {
        carousels[carousel]++;
    }
}

void baggageDeparture() {
    int baggageID = rand() % NUM_BAGS + 1;
    int carousel = bags[baggageID - 1].carousel;
    int destination = bags[baggageID - 1].destination;

    printf("Baggage %d has departed from carousel %d and is destined for carousel %d.\n", baggageID, carousel, destination);

    if (carousels[carousel] == 0) {
        printf("Carousel %d is empty. Baggage cannot depart.\n", carousel);
    } else {
        carousels[carousel]--;
    }
}

int main() {
    srand(time(NULL));
    init();

    for (int i = 0; i < NUM_BAGS; i++) {
        baggageArrival();
        baggageDeparture();
    }

    return 0;
}