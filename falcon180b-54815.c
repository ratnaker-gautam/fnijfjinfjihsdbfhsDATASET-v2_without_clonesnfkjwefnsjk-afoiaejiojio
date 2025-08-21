//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_WEIGHT 50
#define MAX_BAG_SIZE 100
#define MAX_BAG_VALUE 1000

struct Bag {
    int id;
    int weight;
    int size;
    int value;
    int destination;
};

void generateBags(struct Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
        bags[i].value = rand() % MAX_BAG_VALUE + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
    }
}

void sortBags(struct Bag bags[]) {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                struct Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void printBags(struct Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Weight %dkg, Size %dL, Value $%d, Destination %d\n",
               bags[i].id, bags[i].weight, bags[i].size, bags[i].value, bags[i].destination);
    }
}

int main() {
    struct Bag bags[NUM_BAGS];
    generateBags(bags);
    sortBags(bags);
    printBags(bags);
    return 0;
}