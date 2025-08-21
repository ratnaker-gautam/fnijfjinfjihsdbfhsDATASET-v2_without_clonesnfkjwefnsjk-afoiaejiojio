//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_SIZE 10
#define BAG_WEIGHT 50
#define BAG_VALUE 1000

struct Bag {
    int id;
    int weight;
    int value;
    int destination;
};

void generateBags(struct Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % BAG_WEIGHT + 1;
        bags[i].value = BAG_VALUE;
        bags[i].destination = rand() % 10 + 1;
    }
}

void printBag(struct Bag bag) {
    printf("ID: %d\n", bag.id);
    printf("Weight: %d kg\n", bag.weight);
    printf("Value: $%d\n", bag.value);
    printf("Destination: %d\n", bag.destination);
}

int main() {
    struct Bag bags[NUM_BAGS];
    generateBags(bags);

    int source = 1;
    int destination = 2;

    printf("Baggage handling system for flight from %d to %d:\n", source, destination);

    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == destination) {
            printf("Bag %d transferred successfully.\n", bags[i].id);
        } else {
            printf("Bag %d misplaced. Destination: %d\n", bags[i].id, bags[i].destination);
        }
    }

    return 0;
}