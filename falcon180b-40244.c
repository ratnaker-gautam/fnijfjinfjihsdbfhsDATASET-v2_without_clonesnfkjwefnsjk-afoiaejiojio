//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 10

typedef struct {
    int id;
    int destination_carousel;
} Bag;

void generate_bags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination_carousel = rand() % NUM_CAROUSELS + 1;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d destination carousel: %d\n", bag.id, bag.destination_carousel);
}

void sort_bags(Bag bags[]) {
    int i, j;
    for (i = 0; i < NUM_BAGS - 1; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination_carousel > bags[j].destination_carousel) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distribute_bags(Bag bags[], int carousels[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        carousels[bags[i].destination_carousel - 1]++;
    }
}

int main() {
    srand(time(0));
    Bag bags[NUM_BAGS];
    int carousels[NUM_CAROUSELS];
    generate_bags(bags);
    sort_bags(bags);
    distribute_bags(bags, carousels);
    printf("Bags distributed to carousels:\n");
    for (int i = 1; i <= NUM_CAROUSELS; i++) {
        printf("Carousel %d has %d bags\n", i, carousels[i - 1]);
    }
    return 0;
}