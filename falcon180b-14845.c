//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 3

typedef struct {
    int id;
    char *destination;
} Bag;

Bag bags[NUM_BAGS];
int carousel_status[NUM_CAROUSELS];

void init_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = (char *)malloc(10 * sizeof(char));
        sprintf(bags[i].destination, "Destination %d", i + 1);
    }
}

void print_bags(int carousel) {
    printf("Bags on carousel %d:\n", carousel);
    for (int i = 0; i < NUM_BAGS; i++) {
        if (carousel_status[carousel] & (1 << i)) {
            printf("Bag %d -> %s\n", bags[i].id, bags[i].destination);
        }
    }
}

void simulate() {
    srand(time(NULL));

    init_bags();

    int num_bags_per_carousel = NUM_BAGS / NUM_CAROUSELS;
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        for (int j = 0; j < num_bags_per_carousel; j++) {
            int bag_id = rand() % NUM_BAGS;
            while (carousel_status[i] & (1 << bag_id)) {
                bag_id = rand() % NUM_BAGS;
            }
            carousel_status[i] |= (1 << bag_id);
        }
    }

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        print_bags(i);
    }
}

int main() {
    simulate();
    return 0;
}