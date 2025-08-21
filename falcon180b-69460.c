//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 10
#define BAG_SIZE 10

typedef struct {
    int id;
    int destination_carousel;
} Bag;

void generate_bags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination_carousel = rand() % NUM_CAROUSELS;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d is destined for carousel %d\n", bag.id, bag.destination_carousel);
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    generate_bags(bags);

    int carousels[NUM_CAROUSELS];

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = i + 1;
    }

    int num_bags_left = NUM_BAGS;

    while (num_bags_left > 0) {
        int bag_index = rand() % NUM_BAGS;
        Bag bag = bags[bag_index];

        int carousel_index = bag.destination_carousel - 1;

        if (carousels[carousel_index] == 0) {
            // Carousel is empty, place bag on it
            carousels[carousel_index] = bag.id;
            printf("Bag %d placed on carousel %d\n", bag.id, carousel_index + 1);
            num_bags_left--;
        } else {
            // Carousel is not empty, try again
            continue;
        }
    }

    return 0;
}