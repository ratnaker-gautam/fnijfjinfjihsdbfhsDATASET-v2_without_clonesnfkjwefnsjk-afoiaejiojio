//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_TYPES 5

enum bag_type {
    SMALL,
    MEDIUM,
    LARGE,
    OVERSIZED,
    DELICATE
};

struct bag {
    enum bag_type type;
    int weight;
    int value;
};

void generate_bag(struct bag* bag) {
    bag->type = rand() % BAG_TYPES;
    bag->weight = rand() % 50 + 1;
    bag->value = rand() % 1000 + 1;
}

void print_bag(const struct bag* bag) {
    switch (bag->type) {
        case SMALL:
            printf("Small bag (weight: %d, value: $%d)\n", bag->weight, bag->value);
            break;
        case MEDIUM:
            printf("Medium bag (weight: %d, value: $%d)\n", bag->weight, bag->value);
            break;
        case LARGE:
            printf("Large bag (weight: %d, value: $%d)\n", bag->weight, bag->value);
            break;
        case OVERSIZED:
            printf("Oversized bag (weight: %d, value: $%d)\n", bag->weight, bag->value);
            break;
        case DELICATE:
            printf("Delicate bag (weight: %d, value: $%d)\n", bag->weight, bag->value);
            break;
    }
}

int main() {
    srand(time(NULL));

    struct bag bags[NUM_BAGS];

    for (int i = 0; i < NUM_BAGS; ++i) {
        generate_bag(&bags[i]);
    }

    int total_weight = 0;
    int total_value = 0;

    for (int i = 0; i < NUM_BAGS; ++i) {
        total_weight += bags[i].weight;
        total_value += bags[i].value;
        print_bag(&bags[i]);
    }

    printf("Total weight: %d\n", total_weight);
    printf("Total value: $%d\n", total_value);

    return 0;
}