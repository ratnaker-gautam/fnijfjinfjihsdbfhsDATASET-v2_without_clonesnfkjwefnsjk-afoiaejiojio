//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 3

typedef struct {
    int id;
    char destination;
    int carousel;
} Bag;

void init_bags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + (rand() % 26);
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d: Destination - %c, Carousel - %d\n", bag.id, bag.destination, bag.carousel);
}

void move_bag(Bag bags[], int from_carousel, int to_carousel) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == from_carousel && bags[i].destination == 'A') {
            bags[i].carousel = to_carousel;
            printf("Bag %d moved from Carousel %d to Carousel %d\n", bags[i].id, from_carousel, to_carousel);
            break;
        }
    }
}

int main() {
    srand(time(0));

    Bag bags[NUM_BAGS];
    init_bags(bags);

    int num_bags_moved = 0;

    while (num_bags_moved < NUM_BAGS) {
        int from_carousel = rand() % NUM_CAROUSELS;
        int to_carousel = rand() % NUM_CAROUSELS;

        if (from_carousel!= to_carousel) {
            move_bag(bags, from_carousel, to_carousel);
            num_bags_moved++;
        }
    }

    printf("All bags have been moved to their respective carousels.\n");

    return 0;
}