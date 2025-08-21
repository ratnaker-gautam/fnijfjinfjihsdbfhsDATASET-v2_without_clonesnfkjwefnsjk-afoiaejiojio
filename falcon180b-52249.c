//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 4

typedef struct {
    int destination;
    int bag_index;
} Bag;

Bag bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].bag_index = i;
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d -> %d\n", bags[i].destination, bags[i].bag_index);
    }
}

void sort_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (destinations[bags[i].destination] > destinations[bags[j].destination]) {
                int temp_dest = bags[i].destination;
                bags[i].destination = bags[j].destination;
                bags[j].destination = temp_dest;
            }
        }
    }
}

void move_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        destinations[bags[i].destination]++;
    }
}

int main() {
    initialize();
    print_bags();
    sort_bags();
    move_bags();
    print_bags();
    return 0;
}