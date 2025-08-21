//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define MAX_BAGS_PER_CAROUSEL 25

typedef struct {
    int id;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_carousels() {
    int i;

    for (i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d: ", i + 1);
        int count = 0;
        while (carousels[i]!= 0 && count < MAX_BAGS_PER_CAROUSEL) {
            printf("%d ", carousels[i]);
            carousels[i] = carousels[i] + 1;
            count++;
        }
        printf("\n");
    }
}

int main() {
    initialize();
    print_carousels();

    return 0;
}