//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10
#define CAROUSEL_SIZE 20

typedef struct {
    int id;
    int carousel;
    int position;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = 0;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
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

void move_bags() {
    int i, j, k;

    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].position == 0) {
            for (j = 0; j < NUM_CAROUSELS; j++) {
                if (carousels[j] & (1 << bags[i].carousel)) {
                    bags[i].position = j;
                    break;
                }
            }
        }

        if (bags[i].position!= 0) {
            for (k = 0; k < NUM_CAROUSELS; k++) {
                if (k!= bags[i].position && carousels[k] & (1 << bags[i].carousel)) {
                    carousels[k] ^= (1 << bags[i].carousel);
                    carousels[bags[i].position] |= (1 << bags[i].carousel);
                    bags[i].position = k;
                    break;
                }
            }
        }
    }
}

int main() {
    init();

    int i;

    while (1) {
        move_bags();
        print_carousels();

        printf("Press any key to continue...\n");
        getchar();
    }

    return 0;
}