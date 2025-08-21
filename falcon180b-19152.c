//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_SIZE 10
#define NUM_CAROUSELS 5
#define CAROUSEL_SIZE 20

typedef struct {
    int id;
    int carousel;
    int position;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = 0;
    }
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_carousels() {
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d: ", i + 1);
        for (int j = 0; j < CAROUSEL_SIZE; j++) {
            if (carousels[i] & (1 << j)) {
                printf("Bag %d ", j + 1);
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    int num_moves = 0;
    while (num_moves < NUM_BAGS * 2) {
        print_carousels();
        int from_carousel, to_carousel, from_pos, to_pos;
        scanf("%d %d %d %d", &from_carousel, &to_carousel, &from_pos, &to_pos);
        if (from_carousel >= 0 && from_carousel < NUM_CAROUSELS &&
            to_carousel >= 0 && to_carousel < NUM_CAROUSELS &&
            from_pos >= 0 && from_pos < CAROUSEL_SIZE &&
            to_pos >= 0 && to_pos < CAROUSEL_SIZE) {
            Bag bag = bags[from_carousel * CAROUSEL_SIZE + from_pos];
            if (bag.carousel == from_carousel && bag.position == from_pos) {
                carousels[from_carousel] ^= (1 << from_pos);
                carousels[to_carousel] |= (1 << to_pos);
                bag.carousel = to_carousel;
                bag.position = to_pos;
                num_moves++;
            }
        }
    }
    return 0;
}