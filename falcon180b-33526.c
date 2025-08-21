//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_SIZE 50
#define NUM_CAROUSELS 10
#define WAIT_TIME 5
#define MAX_WAIT_TIME 20
#define BAG_WEIGHT_LIMIT 50

typedef struct {
    int weight;
    int carousel;
} Bag;

void generateBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % BAG_SIZE + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void printBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Weight %d, Carousel %d\n", i, bags[i].weight, bags[i].carousel);
    }
}

void sortBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel = bags[i].carousel;
        int weight = bags[i].weight;
        printf("Bag %d placed on Carousel %d\n", i, carousel);
        if (weight > BAG_WEIGHT_LIMIT) {
            printf("Bag %d is overweight and will be removed\n", i);
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    sortBags(bags);
    distributeBags(bags);
    return 0;
}