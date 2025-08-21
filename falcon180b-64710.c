//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10
#define MAX_WEIGHT 50

typedef struct {
    int weight;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % MAX_WEIGHT + 1;
        bags[i].destination = rand() % NUM_CAROUSELS;
    }
}

void printBag(int index) {
    printf("Bag %d weighs %d kg and is destined for carousel %d\n", index, bags[index].weight, bags[index].destination);
}

void sortBags() {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = 0; j < NUM_BAGS - 1 - i; j++) {
            if (bags[j].weight > bags[j + 1].weight) {
                Bag temp = bags[j];
                bags[j] = bags[j + 1];
                bags[j + 1] = temp;
            }
        }
    }
}

void distributeBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel = bags[i].destination;
        carousels[carousel] += bags[i].weight;
    }
}

int main() {
    srand(time(NULL));
    initBags();
    sortBags();
    distributeBags();

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d has a total weight of %d kg\n", i, carousels[i]);
    }

    return 0;
}