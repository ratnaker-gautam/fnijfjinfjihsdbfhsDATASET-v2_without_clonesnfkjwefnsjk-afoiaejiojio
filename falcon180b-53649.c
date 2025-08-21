//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 50

typedef struct {
    int destination;
    bool claimed;
} Bag;

Bag bags[NUM_BAGS];
Bag destinations[NUM_DESTINATIONS];
int num_bags_claimed = 0;

void init_bags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].claimed = false;
    }
}

void init_destinations() {
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i].destination = i;
        destinations[i].claimed = false;
    }
}

void claim_bag(int bag_index) {
    int destination = bags[bag_index].destination;
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        if (destinations[i].destination == destination &&!destinations[i].claimed) {
            destinations[i].claimed = true;
            num_bags_claimed++;
            break;
        }
    }
    bags[bag_index].claimed = true;
}

int main() {
    init_bags();
    init_destinations();

    int num_unclaimed_bags = NUM_BAGS;

    while (num_unclaimed_bags > 0) {
        int bag_index = rand() % NUM_BAGS;
        if (!bags[bag_index].claimed) {
            claim_bag(bag_index);
            num_unclaimed_bags--;
        }
    }

    printf("Total number of bags claimed: %d\n", num_bags_claimed);

    return 0;
}