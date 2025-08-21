//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define NUM_BAG_TYPES 3
#define MAX_BAG_SIZE 50
#define MIN_BAG_SIZE 20
#define BAG_SIZE_RANGE (MAX_BAG_SIZE - MIN_BAG_SIZE) + 1

enum bag_type {
    SMALL,
    MEDIUM,
    LARGE
};

struct bag {
    int size;
    enum bag_type type;
    int destination_carousel;
};

int main() {
    srand(time(NULL));
    struct bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].size = rand() % BAG_SIZE_RANGE + MIN_BAG_SIZE;
        bags[i].type = rand() % NUM_BAG_TYPES;
        bags[i].destination_carousel = rand() % NUM_CAROUSELS;
    }

    int carousels[NUM_CAROUSELS];
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = -1;
    }

    printf("Baggage handling simulation started...\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel = bags[i].destination_carousel;
        while (carousels[carousel]!= -1) {
            carousel = rand() % NUM_CAROUSELS;
        }
        carousels[carousel] = i;
        printf("Bag %d with size %d and type %d is headed to carousel %d\n", i, bags[i].size, bags[i].type, carousel);
    }

    printf("\nBaggage handling simulation complete.\n");
    return 0;
}