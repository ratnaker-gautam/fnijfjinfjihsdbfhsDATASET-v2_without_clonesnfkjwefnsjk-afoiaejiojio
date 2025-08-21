//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 10

struct Bag {
    int destination;
    int weight;
    int is_lost;
};

struct Destination {
    int index;
    int num_bags;
};

void init_destinations(struct Destination* dests) {
    int i;
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        dests[i].index = i;
        dests[i].num_bags = 0;
    }
}

void init_bags(struct Bag* bags) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % BAG_SIZE;
        bags[i].is_lost = 0;
    }
}

void sort_bags(struct Bag* bags) {
    int i, j;
    for (i = 0; i < NUM_BAGS - 1; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                struct Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void print_bags(struct Bag* bags) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d, Weight %d\n", i, bags[i].destination, bags[i].weight);
    }
}

void print_destinations(struct Destination* dests) {
    int i;
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        printf("Destination %d: %d bags\n", i, dests[i].num_bags);
    }
}

int main() {
    srand(time(NULL));

    struct Bag bags[NUM_BAGS];
    init_bags(bags);
    sort_bags(bags);

    struct Destination dests[NUM_DESTINATIONS];
    init_destinations(dests);

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        dests[bags[i].destination].num_bags++;
    }

    print_bags(bags);
    print_destinations(dests);

    return 0;
}