//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10

typedef struct {
    int id;
    char destination[20];
    char owner[20];
    int weight;
} Bag;

Bag bags[NUM_BAGS];
int carousel_index[NUM_BAGS];
int num_bags_arrived = 0;

void generate_bags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "Destination %d", rand() % 10 + 1);
        sprintf(bags[i].owner, "Owner %d", rand() % 10 + 1);
        bags[i].weight = rand() % BAG_SIZE + 1;
    }
}

void print_carousel(int index) {
    printf("Carousel %d:\n", index + 1);
    for (int i = 0; i < NUM_BAGS; i++) {
        if (carousel_index[i] == index) {
            printf("  %d - %s - %s - %d kg\n", bags[i].id, bags[i].destination, bags[i].owner, bags[i].weight);
        }
    }
}

int main() {
    generate_bags();
    for (int i = 0; i < NUM_BAGS; i++) {
        carousel_index[i] = rand() % NUM_CAROUSELS;
    }

    int num_carousels_full = 0;
    while (num_bags_arrived < NUM_BAGS) {
        int carousel_full = 0;
        for (int i = 0; i < NUM_CAROUSELS; i++) {
            if (carousel_index[num_bags_arrived] == i) {
                if (carousel_full) {
                    printf("Carousel %d is full, diverting baggage to Carousel %d...\n", i + 1, (i + 1) % NUM_CAROUSELS);
                    carousel_index[num_bags_arrived] = (i + 1) % NUM_CAROUSELS;
                } else {
                    carousel_full = 1;
                }
            }
        }
        if (!carousel_full) {
            num_carousels_full++;
        }
        num_bags_arrived++;
    }

    printf("All %d bags have arrived at the airport.\n", NUM_BAGS);
    printf("Number of carousels full: %d\n", num_carousels_full);

    return 0;
}