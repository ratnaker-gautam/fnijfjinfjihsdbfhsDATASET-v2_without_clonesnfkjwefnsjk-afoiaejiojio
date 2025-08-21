//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_DELAY 500 // Time in milliseconds for a bag to move to the next carousel

typedef struct {
    int carousel;
    int destination;
    int time_left;
} Bag;

void init_bags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].time_left = BAG_DELAY;
    }
}

void move_bags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].time_left > 0) {
            bags[i].time_left--;
        } else {
            int new_carousel = (bags[i].carousel + 1) % NUM_CAROUSELS;
            bags[i].carousel = new_carousel;
            bags[i].time_left = BAG_DELAY;
        }
    }
}

void print_bags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Carousel %d -> %d (%d ms left)\n", i, bags[i].carousel, bags[i].destination, bags[i].time_left);
    }
}

int main() {
    srand(time(0));

    Bag bags[NUM_BAGS];
    init_bags(bags);

    int num_steps = 0;
    while (1) {
        move_bags(bags);
        num_steps++;

        if (num_steps % 100 == 0) {
            printf("Step %d:\n", num_steps);
            print_bags(bags);
        }

        if (num_steps == 10000) {
            break;
        }
    }

    return 0;
}