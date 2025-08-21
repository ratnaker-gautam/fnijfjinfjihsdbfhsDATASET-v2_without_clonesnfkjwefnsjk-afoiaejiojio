//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ephemeral
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define NUM_DESTINATIONS 10
#define DELAY 2

typedef struct {
    int carousel;
    int destination;
    int time_left;
} Bag;

void init_bags(Bag bags[]) {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].time_left = DELAY;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d: Carousel %d -> Destination %d (%d seconds left)\n", bag.carousel, bag.destination, bag.destination, bag.time_left);
}

void move_bags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].time_left > 0) {
            bags[i].time_left--;
        } else {
            printf("Bag %d has reached its destination.\n", bags[i].carousel);
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    init_bags(bags);

    int i;
    for (i = 0; i < 10; i++) {
        move_bags(bags);
        printf("\n");
    }

    return 0;
}