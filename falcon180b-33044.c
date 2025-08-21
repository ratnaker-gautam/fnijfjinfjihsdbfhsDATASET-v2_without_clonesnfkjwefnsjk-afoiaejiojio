//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 50

typedef struct {
    int id;
    int destination;
    int carousel;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].carousel = -1;
        bags[i].status = 0;
    }
    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("%d -> %d (%d)\n", bags[i].id, bags[i].destination, bags[i].status);
    }
}

void move_bag(int bag_id, int from_carousel, int to_carousel) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == bag_id) {
            bags[i].carousel = to_carousel;
            bags[i].status = 1;
            break;
        }
    }
    carousels[to_carousel]++;
    carousels[from_carousel]--;
}

void main() {
    srand(time(NULL));
    initialize();
    int i, j;
    while (1) {
        printf("Current status:\n");
        print_bags();
        for (i = 0; i < NUM_CAROUSELS; i++) {
            if (carousels[i] > 0) {
                for (j = 0; j < carousels[i]; j++) {
                    int bag_id = bags[i * BAG_SIZE + j].id;
                    int destination_carousel = bags[i * BAG_SIZE + j].destination;
                    move_bag(bag_id, i, destination_carousel);
                }
            }
        }
    }
}