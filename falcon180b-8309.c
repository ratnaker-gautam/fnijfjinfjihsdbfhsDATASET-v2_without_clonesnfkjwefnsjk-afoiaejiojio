//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_SIZE 50
#define BAG_TYPES 4
#define BAG_OWNERS 10

// Struct to represent a bag
typedef struct {
    int id;
    int owner;
    int type;
    int size;
} Bag;

// Function to generate a random bag
Bag generateBag() {
    Bag bag;
    bag.id = rand() % NUM_BAGS;
    bag.owner = rand() % BAG_OWNERS;
    bag.type = rand() % BAG_TYPES;
    bag.size = rand() % BAG_SIZE;
    return bag;
}

// Function to print a bag
void printBag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Owner: %d\n", bag.owner);
    printf("Type: %d\n", bag.type);
    printf("Size: %d\n", bag.size);
}

// Function to simulate baggage handling
void baggageHandling(Bag bags[], int numBags) {
    srand(time(NULL));
    for (int i = 0; i < numBags; i++) {
        Bag bag = generateBag();
        printf("Bag %d has been generated:\n", bag.id);
        printBag(bag);
        int conveyorBelt = rand() % 3;
        switch (conveyorBelt) {
            case 0:
                printf("Bag %d is on conveyor belt A.\n", bag.id);
                break;
            case 1:
                printf("Bag %d is on conveyor belt B.\n", bag.id);
                break;
            case 2:
                printf("Bag %d is on conveyor belt C.\n", bag.id);
                break;
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    baggageHandling(bags, NUM_BAGS);
    return 0;
}