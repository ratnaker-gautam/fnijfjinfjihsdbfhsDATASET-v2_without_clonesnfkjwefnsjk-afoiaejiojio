//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 3
#define MAX_BAG_WEIGHT 50
#define MAX_CAROUSEL_WEIGHT 200

typedef struct {
    int weight;
    char destination[20];
} Bag;

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    int i, j, carousel_weight[NUM_CAROUSELS] = {0};

    // Populate bags with random weights and destinations
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
        sprintf(bags[i].destination, "Carousel %d", rand() % NUM_CAROUSELS + 1);
    }

    // Sort bags by weight
    for (i = 0; i < NUM_BAGS - 1; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }

    // Distribute bags to carousels
    for (i = 0; i < NUM_BAGS; i++) {
        int carousel = rand() % NUM_CAROUSELS;
        carousel_weight[carousel] += bags[i].weight;
        if (carousel_weight[carousel] > MAX_CAROUSEL_WEIGHT) {
            printf("Carousel %d is overloaded! ", carousel + 1);
            exit(1);
        }
    }

    printf("All bags successfully distributed.\n");

    return 0;
}