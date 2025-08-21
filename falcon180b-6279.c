//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = -1;
    }
}

void print_bags() {
    int i;

    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: ID %d, Destination %d\n", i + 1, bags[i].id, bags[i].destination);
    }
}

void print_carousels() {
    int i;

    for (i = 0; i < NUM_CAROUSELS; i++) {
        if (carousels[i] >= 0) {
            printf("Carousel %d: Bag %d\n", i + 1, carousels[i]);
        } else {
            printf("Carousel %d: Empty\n", i + 1);
        }
    }
}

int main() {
    int i;

    init();

    print_bags();
    print_carousels();

    for (i = 0; i < NUM_BAGS; i++) {
        int destination_carousel = bags[i].destination;

        while (carousels[destination_carousel] >= 0) {
            destination_carousel = (destination_carousel + 1) % NUM_CAROUSELS;
        }

        carousels[destination_carousel] = i;
    }

    print_bags();
    print_carousels();

    return 0;
}