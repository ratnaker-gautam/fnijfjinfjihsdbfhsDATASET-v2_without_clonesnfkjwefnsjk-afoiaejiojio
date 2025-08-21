//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 4
#define BAG_SIZE (rand() % 101)

typedef struct {
    int id;
    int size;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; ++i) {
        bags[i].id = i + 1;
        bags[i].size = BAG_SIZE;
        bags[i].carousel = -1;
    }
    for (int i = 0; i < NUM_CAROUSELS; ++i) {
        carousels[i] = 0;
    }
}

void processBag(int id) {
    for (int i = 0; i < NUM_CAROUSELS; ++i) {
        if (carousels[i] == id) {
            printf("Bag %d collected from carousel %d\n", id, i + 1);
            break;
        }
    }
}

void main() {
    init();
    int numBags = 0;
    int numLostBags = 0;
    while (numBags < NUM_BAGS) {
        int id = rand() % NUM_BAGS + 1;
        if (bags[id - 1].carousel == -1) {
            int carousel = rand() % NUM_CAROUSELS;
            while (carousels[carousel]!= -1) {
                carousel = (carousel + 1) % NUM_CAROUSELS;
            }
            bags[id - 1].carousel = carousel + 1;
            carousels[carousel] = id;
            printf("Bag %d placed on carousel %d\n", id, carousel + 1);
            ++numBags;
        } else {
            ++numLostBags;
        }
    }
    printf("Total bags: %d\n", NUM_BAGS);
    printf("Lost bags: %d\n", numLostBags);
    printf("Collected bags: %d\n", NUM_BAGS - numLostBags);
}