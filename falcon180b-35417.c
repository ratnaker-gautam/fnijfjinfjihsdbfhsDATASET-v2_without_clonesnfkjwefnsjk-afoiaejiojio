//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_BINS 20
#define BAG_SIZE 100

typedef struct bag {
    int id;
    int destination;
    int bin;
} Bag;

void init_bags(Bag* bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].bin = -1;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d: Destination %d, Bin %d\n", bag.id, bag.destination, bag.bin);
}

void sort_bags(Bag* bags, int num_bins) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].bin == -1) {
            int best_bin = -1;
            int best_dist = 9999;
            for (int j = 0; j < num_bins; j++) {
                int dist = abs(bags[i].destination - j);
                if (dist < best_dist) {
                    best_dist = dist;
                    best_bin = j;
                }
            }
            bags[i].bin = best_bin;
        }
    }
}

void unload_bags(Bag* bags, int num_bins) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].bin!= -1) {
            printf("Unloading Bag %d from Bin %d\n", bags[i].id, bags[i].bin);
        }
    }
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    init_bags(bags);
    sort_bags(bags, NUM_BINS);
    unload_bags(bags, NUM_BINS);
    return 0;
}