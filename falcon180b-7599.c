//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10

typedef struct {
    int id;
    int destination;
    int carousel;
    int size;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].size = rand() % BAG_SIZE + 1;
    }
    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: ID = %d, Destination = %d, Size = %d\n", i + 1, bags[i].id, bags[i].destination, bags[i].size);
    }
}

void print_carousels() {
    int i;
    for (i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d: ", i + 1);
        for (int j = 0; j < BAG_SIZE; j++) {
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
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void load_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        int carousel = bags[i].destination - 1;
        int pos = 0;
        while ((carousels[carousel] & (1 << pos))!= 0) {
            pos++;
        }
        carousels[carousel] |= (1 << pos);
    }
}

void unload_bags() {
    int i;
    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

int main() {
    initialize();
    print_bags();
    sort_bags();
    load_bags();
    print_carousels();
    unload_bags();
    return 0;
}