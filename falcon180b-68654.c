//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 100

typedef struct {
    int weight;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];
int num_destinations;
int num_bags;

void init() {
    srand(time(NULL));
    num_destinations = rand() % NUM_DESTINATIONS + 1;
    for (int i = 0; i < num_destinations; i++) {
        destinations[i] = rand() % NUM_DESTINATIONS;
    }
    num_bags = rand() % NUM_BAGS + 1;
    for (int i = 0; i < num_bags; i++) {
        bags[i].weight = rand() % 50 + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
    }
}

void print_bags() {
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d: weight %d, destination %d\n", i + 1, bags[i].weight, bags[i].destination);
    }
}

void sort_bags() {
    for (int i = 0; i < num_bags - 1; i++) {
        for (int j = i + 1; j < num_bags; j++) {
            if (bags[j].destination < bags[i].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    init();
    print_bags();
    sort_bags();
    print_bags();
    return 0;
}