//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define NUM_BAG_TYPES 5

enum bag_type {
    SMALL,
    MEDIUM,
    LARGE,
    XLARGE,
    XXLARGE
};

struct bag {
    enum bag_type type;
    int carousel;
    int destination;
};

void generate_bags(struct bag bags[]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].type = rand() % NUM_BAG_TYPES;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % 100;
    }
}

void sort_bags(struct bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                struct bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void print_bags(struct bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Type %d, Carousel %d, Destination %d\n", i, bags[i].type, bags[i].carousel, bags[i].destination);
    }
}

int main() {
    struct bag bags[NUM_BAGS];

    generate_bags(bags);
    sort_bags(bags);
    print_bags(bags);

    return 0;
}