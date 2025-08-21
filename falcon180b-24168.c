//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_DESTINATIONS 10
#define BAG_SIZE 10

typedef struct {
    int destination;
    int weight;
} Bag;

Bag bags[NUM_BAGS];
int destination_weights[NUM_DESTINATIONS];

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % BAG_SIZE + 1;
    }
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destination_weights[i] = 0;
    }
}

void sort_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination == bags[j].destination) {
                if (bags[i].weight > bags[j].weight) {
                    Bag temp = bags[i];
                    bags[i] = bags[j];
                    bags[j] = temp;
                }
            } else if (bags[i].destination < bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distribute_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        destination_weights[bags[i].destination] += bags[i].weight;
    }
}

void print_results() {
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        printf("Destination %d: %d bags, total weight %d\n", i, destination_weights[i], destination_weights[i] * BAG_SIZE);
    }
}

int main() {
    initialize();
    sort_bags();
    distribute_bags();
    print_results();
    return 0;
}