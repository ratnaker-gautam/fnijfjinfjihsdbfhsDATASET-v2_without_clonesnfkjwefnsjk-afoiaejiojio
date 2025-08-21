//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 5
#define BAG_SIZE 50

typedef struct {
    int destination;
    int weight;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int destination_weights[NUM_DESTINATIONS];

void init_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % BAG_SIZE + 1;
        bags[i].status = 0;
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination: %d, Weight: %d, Status: %d\n", i, bags[i].destination, bags[i].weight, bags[i].status);
    }
}

void sort_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[j].destination == bags[i].destination && bags[j].weight < bags[i].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_bags();
    print_bags();
    sort_bags();
    print_bags();
    return 0;
}