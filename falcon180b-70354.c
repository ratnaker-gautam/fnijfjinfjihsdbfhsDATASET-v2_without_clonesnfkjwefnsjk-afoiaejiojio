//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_FLIGHTS 10
#define NUM_CAROUSELS 5
#define MAX_BAGS_PER_CAROUSEL 200

typedef struct {
    int flight_id;
    int carousel_id;
    int bag_id;
} Bag;

Bag bags[NUM_BAGS];

void generate_data() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].flight_id = rand() % NUM_FLIGHTS;
        bags[i].carousel_id = rand() % NUM_CAROUSELS;
        bags[i].bag_id = i;
    }
}

void display_bag(Bag bag) {
    printf("Bag %d: Flight %d, Carousel %d\n", bag.bag_id, bag.flight_id, bag.carousel_id);
}

void sort_bags(int carousel_id) {
    int i, j;
    Bag temp;
    for (i = 0; i < MAX_BAGS_PER_CAROUSEL; i++) {
        for (j = i + 1; j < MAX_BAGS_PER_CAROUSEL; j++) {
            if (bags[j].flight_id < bags[i].flight_id) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    generate_data();
    printf("Initial bag data:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        display_bag(bags[i]);
    }
    sort_bags(0);
    printf("\nBags sorted by flight for carousel 0:\n");
    for (int i = 0; i < MAX_BAGS_PER_CAROUSEL; i++) {
        display_bag(bags[i]);
    }
    return 0;
}