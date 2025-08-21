//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 10
#define BAG_WEIGHT 20
#define BAG_VALUE 100

typedef struct {
    int carousel;
    int flight;
} Bag;

void init_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].flight = rand() % 100;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d belongs to flight %d and is currently on carousel %d.\n", bag.flight, bag.flight, bag.carousel);
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    init_bags(bags, NUM_BAGS);

    int num_moved_bags = 0;

    while (num_moved_bags < NUM_BAGS) {
        int source_carousel = rand() % NUM_CAROUSELS;
        int dest_carousel = rand() % NUM_CAROUSELS;

        if (source_carousel == dest_carousel) {
            continue;
        }

        Bag bag = bags[rand() % NUM_BAGS];

        if (bag.carousel == source_carousel) {
            bag.carousel = dest_carousel;
            num_moved_bags++;
        }
    }

    printf("All bags have been moved.\n");

    return 0;
}