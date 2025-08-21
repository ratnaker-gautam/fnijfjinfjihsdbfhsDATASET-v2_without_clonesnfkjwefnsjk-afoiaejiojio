//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define DELAY (rand() % 5)

typedef struct {
    int carousel;
    int destination;
} Bag;

void print_bag(Bag bag) {
    printf("Bag %d is on carousel %d and is destined for %d\n", bag.destination, bag.carousel, bag.destination);
}

void move_bag(Bag *bag, int src_carousel, int dest_carousel) {
    printf("Bag %d is being moved from carousel %d to carousel %d\n", bag->destination, src_carousel, dest_carousel);
    bag->carousel = dest_carousel;
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    int carousels[NUM_CAROUSELS];

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        print_bag(bags[i]);
    }

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = rand() % NUM_BAGS;
    }

    int curr_carousel = 0;

    while (1) {
        curr_carousel = (curr_carousel + 1) % NUM_CAROUSELS;
        Bag curr_bag = bags[carousels[curr_carousel]];
        int dest_carousel = curr_bag.destination;

        if (dest_carousel!= curr_carousel) {
            move_bag(&curr_bag, curr_carousel, dest_carousel);
        }

        usleep(DELAY * 1000000);
    }

    return 0;
}