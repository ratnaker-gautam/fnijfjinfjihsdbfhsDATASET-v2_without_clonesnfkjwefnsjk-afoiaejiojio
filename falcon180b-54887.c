//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_BAG_WEIGHT 50
#define BAG_WEIGHT_RANGE (1, MAX_BAG_WEIGHT)

typedef struct {
    int weight;
    int destination;
    char *owner;
} Bag;

Bag bags[NUM_BAGS];

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
        bags[i].destination = rand() % 10 + 1;
        bags[i].owner = (char*)malloc(20);
        sprintf(bags[i].owner, "Owner %d", i+1);
    }
}

void printBagInfo(Bag bag) {
    printf("Weight: %d kg\n", bag.weight);
    printf("Destination: %d\n", bag.destination);
    printf("Owner: %s\n", bag.owner);
}

int main() {
    generateBags();

    int source = 1;
    int destination = 2;

    printf("Baggage handling system for flight from %d to %d:\n", source, destination);

    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == destination) {
            printf("Bag %d belongs to owner %s and weighs %d kg.\n", i+1, bags[i].owner, bags[i].weight);
            if (bags[i].weight > MAX_BAG_WEIGHT) {
                printf("This bag is overweight and cannot be loaded onto the plane.\n");
            } else {
                printf("This bag has been loaded onto the plane.\n");
            }
        } else {
            printf("Bag %d belongs to owner %s and weighs %d kg.\n", i+1, bags[i].owner, bags[i].weight);
            printf("This bag is not going to destination %d and will be transferred to another flight.\n", destination);
        }
    }

    return 0;
}