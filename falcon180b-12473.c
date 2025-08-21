//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define MAX_BAGS_PER_CAROUSEL 100
#define BAG_SIZE 1

typedef struct {
    int bag_id;
    char destination;
    int carousel_id;
} Bag;

Bag bags[NUM_BAGS];
int num_bags = 0;

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].bag_id = i + 1;
        bags[i].destination = 'A' + rand() % 26;
        bags[i].carousel_id = -1;
        num_bags++;
    }

    int num_carousels = NUM_CAROUSELS;
    int carousels[NUM_CAROUSELS];
    for (int i = 0; i < num_carousels; i++) {
        carousels[i] = i + 1;
    }

    int current_carousel = 0;
    while (num_bags > 0) {
        printf("Carousel %d is currently being unloaded...\n", current_carousel + 1);
        for (int i = 0; i < MAX_BAGS_PER_CAROUSEL && num_bags > 0; i++) {
            int bag_index = rand() % num_bags;
            Bag* bag = &bags[bag_index];

            if (bag->carousel_id == -1) {
                bag->carousel_id = current_carousel + 1;
                num_bags--;
            }
        }
        current_carousel = (current_carousel + 1) % num_carousels;
    }

    return 0;
}