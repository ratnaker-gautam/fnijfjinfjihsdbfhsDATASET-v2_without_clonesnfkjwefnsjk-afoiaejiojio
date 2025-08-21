//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 1
#define CAROUSEL_SIZE 25
#define BAG_DELAY 5

typedef struct {
    int id;
    int carousel;
    int time_left;
} Bag;

void init_bags(Bag bags[NUM_BAGS]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].time_left = BAG_DELAY;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d is on carousel %d with %d seconds left.\n", bag.id, bag.carousel, bag.time_left);
}

void move_bag(Bag bags[NUM_BAGS], int from_carousel, int to_carousel) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == from_carousel) {
            bags[i].carousel = to_carousel;
            bags[i].time_left = BAG_DELAY;
        }
    }
}

void decrement_time(Bag bags[NUM_BAGS]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].time_left--;
        if (bags[i].time_left <= 0) {
            printf("Bag %d has been left behind.\n", bags[i].id);
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    init_bags(bags);

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }

    srand(time(NULL));
    int num_moves = rand() % (NUM_BAGS / 2) + 1;

    int from_carousel, to_carousel;
    for (i = 0; i < num_moves; i++) {
        from_carousel = rand() % NUM_CAROUSELS;
        to_carousel = rand() % NUM_CAROUSELS;
        while (to_carousel == from_carousel) {
            to_carousel = rand() % NUM_CAROUSELS;
        }
        move_bag(bags, from_carousel, to_carousel);
    }

    printf("\nAfter %d moves:\n", num_moves);
    for (i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }

    return 0;
}