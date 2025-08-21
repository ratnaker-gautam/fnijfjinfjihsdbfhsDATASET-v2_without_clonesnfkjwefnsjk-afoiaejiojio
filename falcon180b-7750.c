//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].carousel = -1;
    }
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel!= -1) {
            printf("%d on carousel %d\n", bags[i].id, bags[i].carousel);
        } else {
            printf("%d not claimed\n", bags[i].id);
        }
    }
}

int main() {
    initialize();
    int num_moves = 0;
    while (num_moves < NUM_BAGS) {
        int from_carousel = rand() % NUM_CAROUSELS;
        int to_carousel = rand() % NUM_CAROUSELS;
        while (carousels[to_carousel] >= 5) {
            to_carousel = rand() % NUM_CAROUSELS;
        }
        carousels[to_carousel]++;
        carousels[from_carousel]--;
        int bag_id = bags[from_carousel].id;
        bags[from_carousel].carousel = -1;
        bags[bag_id].carousel = to_carousel;
        num_moves++;
    }
    print_bags();
    return 0;
}