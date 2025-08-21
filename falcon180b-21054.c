//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_WEIGHT 50
#define BAG_SIZE 1

typedef struct {
    int destination;
    int weight;
    int status;
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
        bags[i].status = 0;
    }
}

void displayBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d, Weight %d, Status %d\n", i+1, bags[i].destination, bags[i].weight, bags[i].status);
    }
}

void sortBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS-1; i++) {
        for (int j = i+1; j < NUM_BAGS; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void loadBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Loading Bag %d...\n", i+1);
        printf("Destination: ");
        scanf("%d", &bags[i].destination);
        printf("Weight: ");
        scanf("%d", &bags[i].weight);
    }
}

void unloadBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Unloading Bag %d...\n", i+1);
        printf("Destination: %d\n", bags[i].destination);
        printf("Weight: %d\n", bags[i].weight);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    displayBags(bags);
    sortBags(bags);
    displayBags(bags);
    loadBags(bags, NUM_BAGS);
    unloadBags(bags, NUM_BAGS);
    return 0;
}