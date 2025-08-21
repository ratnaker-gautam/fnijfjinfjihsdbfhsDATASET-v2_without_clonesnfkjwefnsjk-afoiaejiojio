//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10

typedef struct {
    int id;
    int carousel;
    int position;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = -1;
        bags[i].position = -1;
        bags[i].destination = rand() % NUM_CAROUSELS;
    }

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = -1;
    }
}

void print_bag_info(Bag bag) {
    printf("Bag %d: Carousel %d, Position %d, Destination %d\n", bag.id, bag.carousel, bag.position, bag.destination);
}

void move_bag(Bag bag, int new_carousel) {
    if (bag.carousel!= -1) {
        carousels[bag.carousel] = (carousels[bag.carousel] + 1) % BAG_SIZE;
    }

    bag.carousel = new_carousel;
    carousels[new_carousel] = (carousels[new_carousel] + 1) % BAG_SIZE;

    printf("Bag %d moved from Carousel %d to Carousel %d\n", bag.id, bag.carousel, new_carousel);
}

int main() {
    srand(time(NULL));
    init();

    int num_iterations = 100;

    for (int i = 0; i < num_iterations; i++) {
        int bag_id = rand() % NUM_BAGS;
        Bag bag = bags[bag_id];

        if (bag.carousel == -1) {
            int new_carousel = rand() % NUM_CAROUSELS;
            move_bag(bag, new_carousel);
        } else if (bag.carousel == bag.destination) {
            int new_carousel = rand() % NUM_CAROUSELS;
            move_bag(bag, new_carousel);
        }
    }

    return 0;
}