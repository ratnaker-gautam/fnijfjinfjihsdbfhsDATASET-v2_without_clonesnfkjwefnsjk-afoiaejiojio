//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 10
#define BAG_SIZE 4

typedef struct {
    int id;
    char destination[20];
} Bag;

Bag bags[NUM_BAGS];
int num_bags = 0;

void generate_bag(Bag* bag) {
    bag->id = num_bags++;
    sprintf(bag->destination, "Carousel %d", rand() % NUM_CAROUSELS);
}

void print_bag(const Bag* bag) {
    printf("Bag #%d: Destination - Carousel %s\n", bag->id, bag->destination);
}

void process_bag(Bag* bag, int carousel) {
    if (strcmp(bag->destination, "Carousel ") == 0) {
        printf("Bag #%d has been misplaced.\n", bag->id);
    } else if (strcmp(bag->destination, "Carousel ") == 0) {
        printf("Bag #%d has been lost.\n", bag->id);
    } else {
        printf("Bag #%d has been successfully delivered to Carousel %d.\n", bag->id, carousel);
    }
}

void simulate_baggage_handling() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        generate_bag(&bags[i]);
    }

    int carousel_index = rand() % NUM_CAROUSELS;
    printf("Baggage handling system starting up at Carousel %d...\n", carousel_index);

    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel = rand() % NUM_CAROUSELS;
        process_bag(&bags[i], carousel);
    }
}

int main() {
    simulate_baggage_handling();
    return 0;
}