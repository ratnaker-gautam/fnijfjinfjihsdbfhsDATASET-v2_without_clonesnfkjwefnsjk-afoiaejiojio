//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 5

typedef struct {
    int destination;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int destination_counts[NUM_DESTINATIONS];

void initialize_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int destination = rand() % NUM_DESTINATIONS;
        bags[i].destination = destination;
        bags[i].status = 0;
        destination_counts[destination]++;
    }
}

void print_destination_counts() {
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        printf("Destination %d: %d bags\n", i + 1, destination_counts[i]);
    }
}

void sort_bags_by_destination() {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                int temp_destination = bags[i].destination;
                bags[i].destination = bags[j].destination;
                bags[j].destination = temp_destination;
            }
        }
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d, Status %d\n", i + 1, bags[i].destination, bags[i].status);
    }
}

int main() {
    srand(time(NULL));
    initialize_bags();
    print_destination_counts();
    sort_bags_by_destination();
    print_bags();

    return 0;
}