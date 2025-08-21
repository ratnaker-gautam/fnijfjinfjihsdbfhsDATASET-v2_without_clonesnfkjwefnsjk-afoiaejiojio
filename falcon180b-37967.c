//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_WEIGHT_LIMIT 50
#define BAG_SIZE_LIMIT (80 * 50 * 30)

typedef struct {
    int id;
    int weight;
    int size;
    int carousel;
    int destination;
} Bag;

void generate_bag(Bag *bag) {
    bag->id = rand() % NUM_BAGS;
    bag->weight = rand() % BAG_WEIGHT_LIMIT + 1;
    bag->size = rand() % BAG_SIZE_LIMIT + 1;
    bag->carousel = rand() % NUM_CAROUSELS;
    bag->destination = rand() % 2;
}

void print_bag(const Bag *bag) {
    printf("Bag %d: %d kg, %d cm^3, carousel %d, destination %s\n",
           bag->id, bag->weight, bag->size, bag->carousel,
           bag->destination? "international" : "domestic");
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; ++i) {
        generate_bag(&bags[i]);
    }

    int num_domestic = 0;
    int num_international = 0;

    for (int i = 0; i < NUM_BAGS; ++i) {
        if (bags[i].destination == 0) {
            ++num_domestic;
        } else {
            ++num_international;
        }
    }

    printf("Total bags: %d\n", NUM_BAGS);
    printf("Domestic bags: %d (%.2f%%)\n", num_domestic,
           100.0 * num_domestic / NUM_BAGS);
    printf("International bags: %d (%.2f%%)\n", num_international,
           100.0 * num_international / NUM_BAGS);

    return 0;
}