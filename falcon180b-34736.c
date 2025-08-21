//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_BAGS_PER_MINUTE 10

typedef struct {
    int id;
    char destination;
    int weight;
} Bag;

Bag bags[NUM_BAGS];

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % 2? 'A' : 'B';
        bags[i].weight = rand() % 50 + 1;
    }
}

void sortBagsByWeight() {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void loadBags() {
    printf("Loading Bags...\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d with ID %d and weight %dkg is loaded for destination %c\n", i + 1, bags[i].id, bags[i].weight, bags[i].destination);
    }
}

void unloadBags() {
    printf("Unloading Bags...\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d with ID %d and weight %dkg is unloaded for destination %c\n", i + 1, bags[i].id, bags[i].weight, bags[i].destination);
    }
}

int main() {
    generateBags();
    sortBagsByWeight();
    loadBags();
    unloadBags();
    return 0;
}