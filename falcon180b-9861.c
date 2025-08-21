//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 10
#define CAROUSEL_SIZE 25
#define DELAY 2

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }
    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_carousel(int carousel) {
    int i;
    printf("Carousel %d:\n", carousel);
    for (i = 0; i < CAROUSEL_SIZE; i++) {
        if (carousels[carousel] & (1 << i)) {
            printf("  Bag %d\n", i + 1);
        } else {
            printf(" -\n");
        }
    }
}

void move_bag(int bag_id, int from_carousel, int to_carousel) {
    int from_index = bag_id - 1;
    int to_index = (bag_id - 1) % CAROUSEL_SIZE;
    carousels[from_carousel] &= ~(1 << from_index);
    carousels[to_carousel] |= (1 << to_index);
    bags[bag_id - 1].carousel = to_carousel;
}

void main() {
    int i, j;
    init();
    while (1) {
        printf("Current state of the baggage handling system:\n");
        for (i = 0; i < NUM_CAROUSELS; i++) {
            print_carousel(i);
        }
        printf("\n");
        for (i = 0; i < NUM_BAGS; i++) {
            if (bags[i].carousel!= bags[i].destination) {
                move_bag(i + 1, bags[i].carousel, bags[i].destination);
            }
        }
        for (i = 0; i < NUM_CAROUSELS; i++) {
            for (j = 0; j < CAROUSEL_SIZE; j++) {
                if (carousels[i] & (1 << j)) {
                    printf("Bag %d is on carousel %d\n", j + 1, i + 1);
                }
            }
        }
        sleep(DELAY);
    }
}