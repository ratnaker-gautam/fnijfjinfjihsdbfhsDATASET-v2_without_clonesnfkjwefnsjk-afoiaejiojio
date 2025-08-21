//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 50
#define MAX_BAG_WEIGHT 20

typedef struct {
    int id;
    int weight;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void generate_bags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
    }
}

void assign_carousels() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel = rand() % NUM_CAROUSELS;

        while (carousels[carousel] >= BAG_SIZE) {
            carousel = (carousel + 1) % NUM_CAROUSELS;
        }

        bags[i].carousel = carousel;
        carousels[carousel] += bags[i].weight;
    }
}

void print_bags_by_carousel() {
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d:\n", i + 1);

        for (int j = 0; j < NUM_BAGS; j++) {
            if (bags[j].carousel == i) {
                printf("  Bag %d (%d kg)\n", bags[j].id, bags[j].weight);
            }
        }

        printf("\n");
    }
}

int main() {
    generate_bags();
    assign_carousels();
    print_bags_by_carousel();

    return 0;
}