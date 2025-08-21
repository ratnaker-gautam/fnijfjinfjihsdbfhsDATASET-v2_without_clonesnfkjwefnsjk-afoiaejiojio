//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAGS_PER_DEST 10

typedef struct {
    int id;
    char origin;
    char destination;
    int weight;
} Bag;

Bag bags[NUM_BAGS];
char destinations[NUM_DESTINATIONS];
int num_bags_per_dest[NUM_DESTINATIONS];

void initialize() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].origin = 'A' + (rand() % 26);
        bags[i].destination = 'A' + (rand() % 26);
        bags[i].weight = rand() % 50 + 1;
    }

    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = 'A' + i;
        num_bags_per_dest[i] = 0;
    }
}

void distribute_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int dest_index = rand() % NUM_DESTINATIONS;
        int num_bags_at_dest = num_bags_per_dest[dest_index];

        if (num_bags_at_dest < MAX_BAGS_PER_DEST) {
            num_bags_per_dest[dest_index]++;
            bags[i].destination = destinations[dest_index];
        }
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Origin - %c, Destination - %c, Weight - %d\n", bags[i].id, bags[i].origin, bags[i].destination, bags[i].weight);
    }
}

int main() {
    initialize();
    distribute_bags();
    print_bags();

    return 0;
}