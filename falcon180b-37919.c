//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_SIZE 50
#define BAG_SIZE_RANGE 1
#define DESTINATION_RANGE 1
#define BAG_DELAY_RANGE 1

typedef struct {
    int bag_id;
    int size;
    int destination;
    int delay;
} Bag;

Bag bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];
int num_destinations = 0;
int num_bags = 0;

void generate_bags() {
    srand(time(NULL));
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].bag_id = i + 1;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].delay = rand() % BAG_DELAY_RANGE + 1;
    }
}

void generate_destinations() {
    srand(time(NULL));
    int i;
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = rand() % NUM_DESTINATIONS;
    }
}

void print_bag(Bag bag) {
    printf("Bag ID: %d\n", bag.bag_id);
    printf("Size: %d\n", bag.size);
    printf("Destination: %d\n", bag.destination);
    printf("Delay: %d\n", bag.delay);
}

void print_destination(int destination) {
    printf("Destination: %d\n", destination);
}

int main() {
    generate_bags();
    generate_destinations();
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        print_destination(destinations[i]);
    }
    return 0;
}