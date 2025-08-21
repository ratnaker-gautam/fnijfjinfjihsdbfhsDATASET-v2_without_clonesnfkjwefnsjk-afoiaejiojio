//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 5

typedef struct {
    int bag_id;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].bag_id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_bags() {
    printf("Bag ID\tCarousel\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d\t%d\n", bags[i].bag_id, bags[i].carousel);
    }
}

void print_carousels() {
    printf("Carousel\tBags\n");
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printf("%d\t%d\n", i + 1, carousels[i]);
    }
}

int main() {
    initialize();
    print_bags();
    print_carousels();

    return 0;
}