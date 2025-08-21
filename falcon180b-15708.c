//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define NUM_MINUTES_PER_HOUR 60
#define BAG_SIZE 10

typedef struct {
    int carousel;
    int bag;
} Bag;

Bag bags[NUM_BAGS];
int carousel_counts[NUM_CAROUSELS];

void initialize() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].bag = i + 1;
    }
    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousel_counts[i] = 0;
    }
}

void print_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d is on carousel %d\n", bags[i].bag, bags[i].carousel);
    }
}

void print_carousel_counts() {
    int i;
    for (i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d has %d bags\n", i + 1, carousel_counts[i]);
    }
}

void move_bags() {
    int i, j, carousel_index;
    for (i = 0; i < NUM_BAGS; i++) {
        carousel_index = bags[i].carousel;
        if (carousel_counts[carousel_index] >= BAG_SIZE) {
            bags[i].carousel = (carousel_index + 1) % NUM_CAROUSELS;
        } else {
            carousel_counts[carousel_index]++;
        }
    }
}

int main() {
    int hour;
    initialize();
    for (hour = 0; hour < NUM_MINUTES_PER_HOUR; hour++) {
        printf("Hour %d:\n", hour + 1);
        print_bags();
        move_bags();
    }
    return 0;
}