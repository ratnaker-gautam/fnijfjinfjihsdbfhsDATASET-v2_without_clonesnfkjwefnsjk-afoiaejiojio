//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 4
#define MAX_BAG_WAIT_TIME 10

struct bag {
    int flight_number;
    int carousel_number;
    int wait_time;
};

void generate_bags(struct bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].flight_number = rand() % 1000;
        bags[i].carousel_number = rand() % NUM_CAROUSELS;
        bags[i].wait_time = rand() % MAX_BAG_WAIT_TIME;
    }
}

void print_bags(struct bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Flight %d, Carousel %d, Wait time %d\n", i, bags[i].flight_number, bags[i].carousel_number, bags[i].wait_time);
    }
}

void sort_bags(struct bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = 0; j < NUM_BAGS - 1; j++) {
            if (bags[j].wait_time > bags[j + 1].wait_time) {
                struct bag temp = bags[j];
                bags[j] = bags[j + 1];
                bags[j + 1] = temp;
            }
        }
    }
}

int main() {
    struct bag bags[NUM_BAGS];
    generate_bags(bags);
    printf("Unsorted bags:\n");
    print_bags(bags);
    sort_bags(bags);
    printf("\nSorted bags:\n");
    print_bags(bags);
    return 0;
}