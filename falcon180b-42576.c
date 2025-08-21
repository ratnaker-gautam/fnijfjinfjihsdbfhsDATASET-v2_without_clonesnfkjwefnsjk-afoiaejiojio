//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 5
#define MAX_WEIGHT 50
#define MAX_SIZE 100

typedef struct {
    int weight;
    int size;
    int destination;
    int status;
} Bag;

void generateBags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % MAX_WEIGHT;
        bags[i].size = rand() % MAX_SIZE;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].status = 0;
    }
}

void printBags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Weight %d, Size %d, Destination %d, Status %d\n", i, bags[i].weight, bags[i].size, bags[i].destination, bags[i].status);
    }
}

void sortBags(Bag bags[]) {
    int i, j;
    Bag temp;
    for (i = 0; i < NUM_BAGS - 1; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void loadBags(Bag bags[], int numBags) {
    int i;
    for (i = 0; i < numBags; i++) {
        bags[i].status = 1;
    }
}

void unloadBags(Bag bags[], int numBags) {
    int i;
    for (i = 0; i < numBags; i++) {
        bags[i].status = 0;
    }
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    generateBags(bags);
    printBags(bags);
    sortBags(bags);
    loadBags(bags, NUM_BAGS);
    unloadBags(bags, NUM_BAGS);
    return 0;
}