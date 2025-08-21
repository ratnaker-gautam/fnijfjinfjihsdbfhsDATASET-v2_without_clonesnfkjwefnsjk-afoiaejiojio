//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 3
#define CAROUSEL_SIZE 20

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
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

void print_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: ID = %d, Destination = %d\n", i + 1, bags[i].id, bags[i].destination);
    }
}

void print_carousels() {
    int i;
    for (i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d: ", i + 1);
        int j;
        for (j = 0; j < CAROUSEL_SIZE; j++) {
            if (carousels[i] & (1 << j)) {
                printf("Bag %d ", j + 1);
            }
        }
        printf("\n");
    }
}

void sort_bags() {
    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        int destination = bags[i].destination;
        while (carousels[destination - 1] == CAROUSEL_SIZE) {
            destination = (destination + 1) % NUM_CAROUSELS;
        }
        carousels[destination - 1] |= (1 << bags[i].id - 1);
    }
}

int main() {
    initialize();
    print_bags();
    sort_bags();
    print_carousels();

    return 0;
}