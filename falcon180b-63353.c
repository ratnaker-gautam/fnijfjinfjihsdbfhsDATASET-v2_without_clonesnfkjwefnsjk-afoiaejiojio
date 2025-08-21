//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int id;
    int carousel;
    int position;
} Bag;

void init_bags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = 0;
        bags[i].position = 0;
    }
}

void print_bags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d: %d %d\n", i + 1, bags[i].carousel, bags[i].position);
    }
}

void move_bags(Bag bags[NUM_BAGS], int num_moves) {
    for (int i = 0; i < num_moves; i++) {
        int bag_id = rand() % NUM_BAGS;
        Bag *bag = &bags[bag_id];
        int carousel_id = bag->carousel;
        int position_id = bag->position;

        if (position_id == 0) {
            carousel_id = (carousel_id + 1) % NUM_CAROUSELS;
            position_id = BAG_SIZE - 1;
        } else {
            position_id--;
        }

        bag->carousel = carousel_id;
        bag->position = position_id;
    }
}

int main() {
    Bag bags[NUM_BAGS];
    init_bags(bags);

    int num_moves = 100;
    move_bags(bags, num_moves);

    printf("Initial baggage positions:\n");
    print_bags(bags);

    move_bags(bags, num_moves);

    printf("\nFinal baggage positions:\n");
    print_bags(bags);

    return 0;
}