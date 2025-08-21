//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_DESTINATIONS 5
#define MAX_BAG_WEIGHT 50
#define MAX_BAG_SIZE 100
#define PROBABILITY_OF_LOSS 0.01
#define PROBABILITY_OF_DELAY 0.05

struct bag {
    int weight;
    int size;
    int destination;
    int lost;
    int delayed;
};

void generate_bag(struct bag *bag) {
    bag->weight = rand() % MAX_BAG_WEIGHT + 1;
    bag->size = rand() % MAX_BAG_SIZE + 1;
    bag->destination = rand() % NUM_DESTINATIONS;
    bag->lost = 0;
    bag->delayed = 0;
}

void process_bag(struct bag *bag) {
    if (rand() % 100 < PROBABILITY_OF_LOSS) {
        bag->lost = 1;
    } else if (rand() % 100 < PROBABILITY_OF_DELAY) {
        bag->delayed = 1;
    }
}

void print_bag(struct bag *bag) {
    printf("Weight: %d\n", bag->weight);
    printf("Size: %d\n", bag->size);
    printf("Destination: %d\n", bag->destination);
    printf("Lost: %s\n", bag->lost? "Yes" : "No");
    printf("Delayed: %s\n", bag->delayed? "Yes" : "No");
    printf("\n");
}

int main() {
    srand(time(NULL));
    struct bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        generate_bag(&bags[i]);
        process_bag(&bags[i]);
    }
    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(&bags[i]);
    }
    return 0;
}