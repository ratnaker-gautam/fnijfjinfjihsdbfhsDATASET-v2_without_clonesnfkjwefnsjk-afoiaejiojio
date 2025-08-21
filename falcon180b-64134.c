//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_WEIGHT_LIMIT 50
#define CAROUSEL_CAPACITY 20

typedef struct {
    int weight;
    int carousel;
} Bag;

void initialize_bags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % BAG_WEIGHT_LIMIT + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void print_bags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Weight = %d, Carousel = %d\n", i+1, bags[i].weight, bags[i].carousel);
    }
}

void sort_bags(Bag bags[]) {
    int i, j;
    Bag temp;
    for (i = 0; i < NUM_BAGS-1; i++) {
        for (j = i+1; j < NUM_BAGS; j++) {
            if (bags[i].weight > bags[j].weight) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distribute_bags(Bag bags[]) {
    int i, j;
    Bag temp;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].weight <= CAROUSEL_CAPACITY) {
            for (j = 0; j < NUM_CAROUSELS; j++) {
                if (bags[i].carousel == j) {
                    printf("Bag %d placed on Carousel %d\n", i+1, j+1);
                    break;
                }
            }
        } else {
            printf("Bag %d too heavy, cannot be placed on any carousel\n", i+1);
        }
    }
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    initialize_bags(bags);
    printf("Initial bags:\n");
    print_bags(bags);
    sort_bags(bags);
    printf("\nSorted bags by weight:\n");
    print_bags(bags);
    distribute_bags(bags);
    return 0;
}