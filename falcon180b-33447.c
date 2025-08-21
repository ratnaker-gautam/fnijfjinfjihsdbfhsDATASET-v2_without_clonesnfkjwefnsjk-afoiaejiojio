//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_BAGS_PER_DESTINATION 5
#define BAG_SIZE 50

typedef struct {
    int destination;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];
int num_destinations;

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].status = 0;
    }
    num_destinations = rand() % NUM_DESTINATIONS + 1;
}

void print_bag_status() {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].status == 0) {
            printf("Bag %d is in transit\n", i + 1);
        } else {
            printf("Bag %d has arrived at destination %d\n", i + 1, bags[i].destination);
        }
    }
}

void sort_bags() {
    for (int i = 0; i < num_destinations; i++) {
        destinations[i] = -1;
    }
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].status == 0) {
            int j = rand() % num_destinations;
            while (destinations[j]!= -1) {
                j = (j + 1) % num_destinations;
            }
            destinations[j] = i;
            bags[i].status = 1;
        }
    }
}

void main() {
    initialize();
    print_bag_status();
    sort_bags();
    print_bag_status();
}