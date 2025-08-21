//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 10

typedef struct bag {
    int id;
    int destination;
    int carousel;
    int size;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];
int num_bags_per_carousel[NUM_CAROUSELS];

void generate_bags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].size = rand() % BAG_SIZE + 1;
    }
}

void distribute_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel = bags[i].destination;
        carousels[carousel]++;
        num_bags_per_carousel[carousel]++;
    }
}

void print_stats() {
    printf("Baggage Claim Stats:\n");
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d: %d bags\n", i + 1, carousels[i]);
    }
}

int main() {
    generate_bags();
    distribute_bags();
    print_stats();

    return 0;
}