//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define MAX_BAGS_PER_CAROUSEL 50
#define DELAY_BETWEEN_BAGS 1000 // in milliseconds

typedef struct {
    int carousel_id;
    int position;
} Bag;

Bag bags[NUM_BAGS];

void initialize_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel_id = rand() % NUM_CAROUSELS;
        bags[i].position = 0;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d is on carousel %d at position %d\n", bag.position, bag.carousel_id, bag.position);
}

void move_bag(Bag *bag) {
    int new_position = (*bag).position + 1;
    if (new_position >= MAX_BAGS_PER_CAROUSEL) {
        new_position = 0;
        (*bag).carousel_id = rand() % NUM_CAROUSELS;
    }
    (*bag).position = new_position;
    printf("Bag %d moved to carousel %d at position %d\n", (*bag).position, (*bag).carousel_id, (*bag).position);
}

int main() {
    srand(time(NULL));
    initialize_bags();

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        move_bag(&bags[i]);
        printf("Bag %d is now on carousel %d at position %d\n", i, bags[i].carousel_id, bags[i].position);
        usleep(DELAY_BETWEEN_BAGS);
    }

    return 0;
}