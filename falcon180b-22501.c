//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define MAX_BAGS_PER_CAROUSEL 25
#define PROBABILITY_OF_DELAY 0.1
#define DELAY_TIME 10

typedef struct {
    int carousel;
    int time_left;
} Bag;

void initialize_bags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].time_left = DELAY_TIME;
    }
}

void print_bags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d is on carousel %d with %d seconds left.\n", i + 1, bags[i].carousel + 1, bags[i].time_left);
    }
}

void move_bags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].time_left > 0) {
            bags[i].time_left--;
        } else {
            bags[i].carousel = (bags[i].carousel + 1) % NUM_CAROUSELS;
            bags[i].time_left = DELAY_TIME;
        }
    }
}

void delay_bags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (rand() % 100 < PROBABILITY_OF_DELAY) {
            bags[i].time_left = DELAY_TIME;
        }
    }
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    initialize_bags(bags);

    int num_rounds = 10;

    for (int i = 0; i < num_rounds; i++) {
        printf("Round %d:\n", i + 1);
        print_bags(bags);
        move_bags(bags);
        delay_bags(bags);
    }

    return 0;
}