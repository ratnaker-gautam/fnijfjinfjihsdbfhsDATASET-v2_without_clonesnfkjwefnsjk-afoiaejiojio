//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ada Lovelace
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
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].carousel = -1;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_bags() {
    int i;

    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d, Carousel %d\n", bags[i].id, bags[i].destination, bags[i].carousel);
    }
}

void sort_bags(int start, int end) {
    int i, j, temp;
    Bag swap;

    for (i = start; i < end; i++) {
        for (j = i + 1; j <= end; j++) {
            if (bags[j].destination < bags[i].destination) {
                swap = bags[i];
                bags[i] = bags[j];
                bags[j] = swap;
            }
        }
    }
}

void distribute_bags() {
    int i, j;

    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == -1) {
            for (j = 0; j < NUM_CAROUSELS; j++) {
                if (carousels[j] < BAG_SIZE) {
                    bags[i].carousel = j + 1;
                    carousels[j]++;
                    break;
                }
            }
        }
    }
}

int main() {
    initialize();
    print_bags();
    distribute_bags();
    print_bags();

    return 0;
}