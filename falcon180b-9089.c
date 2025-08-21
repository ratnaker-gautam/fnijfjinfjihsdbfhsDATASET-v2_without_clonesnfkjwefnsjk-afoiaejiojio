//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 3

typedef struct {
    int carousel;
    int bag_index;
} Bag;

Bag bags[NUM_BAGS];
int carousel_occupancy[NUM_CAROUSELS];

void initialize() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].bag_index = i;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousel_occupancy[i] = 0;
    }
}

void print_carousel_occupancy() {
    int i;

    for (i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d: %d bags\n", i + 1, carousel_occupancy[i]);
    }
}

void sort_bags_by_carousel() {
    int i, j;
    Bag temp;

    for (i = 0; i < NUM_BAGS - 1; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].carousel > bags[j].carousel) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void move_bags_to_carousels() {
    int i;

    for (i = 0; i < NUM_BAGS; i++) {
        carousel_occupancy[bags[i].carousel]++;
    }
}

void main() {
    int i;

    initialize();
    printf("Initial bag distribution:\n");
    print_carousel_occupancy();

    move_bags_to_carousels();
    printf("\nBags moved to carousels:\n");
    print_carousel_occupancy();

    sort_bags_by_carousel();
    printf("\nBags sorted by carousel:\n");

    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d is on carousel %d\n", bags[i].bag_index + 1, bags[i].carousel + 1);
    }
}