//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 10
#define TIME_TO_TRAVEL 5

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
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].time_left = TIME_TO_TRAVEL;
    }
}

void print_bags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Carousel %d -> %d (%d seconds left)\n", i, bags[i].carousel, bags[i].destination, bags[i].time_left);
    }
}

void move_bags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].time_left > 0) {
            bags[i].time_left--;
        } else {
            bags[i].carousel = bags[i].destination;
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    init_bags(bags);

    int num_rounds = 10;
    while (num_rounds-- > 0) {
        print_bags(bags);
        move_bags(bags);
    }

    return 0;
}