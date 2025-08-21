//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Dennis Ritchie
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

void initialize() {
    int i, j;
    srand(time(0));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].carousel = -1;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void display_bag(Bag bag) {
    printf("Bag %d: Destination %d, Carousel %d\n", bag.id, bag.destination, bag.carousel);
}

void display_carousel(int carousel) {
    int i, j;

    printf("Carousel %d:\n", carousel);
    for (i = 0; i < NUM_BAGS; i++) {
        if (carousels[carousel] == i) {
            display_bag(bags[i]);
        }
    }
}

int main() {
    int i, j;

    initialize();

    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d placed on carousel %d\n", bags[i].id, bags[i].carousel);
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        display_carousel(i);
    }

    return 0;
}