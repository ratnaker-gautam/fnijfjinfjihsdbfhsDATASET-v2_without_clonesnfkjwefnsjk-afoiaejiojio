//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_NAME_LENGTH 50
#define MAX_BAG_SIZE 80

typedef struct {
    char name[MAX_NAME_LENGTH];
    int destination;
    int bagSize;
    int bagWeight;
} Bag;

void generateBag(Bag* bag) {
    strcpy(bag->name, "Bag ");
    sprintf(&bag->name[4], "%d", rand() % 1000);
    bag->destination = rand() % NUM_DESTINATIONS;
    bag->bagSize = rand() % MAX_BAG_SIZE + 1;
    bag->bagWeight = rand() % 100;
}

void printBag(Bag* bag) {
    printf("Name: %s\n", bag->name);
    printf("Destination: %d\n", bag->destination);
    printf("Size: %d\n", bag->bagSize);
    printf("Weight: %d\n\n", bag->bagWeight);
}

void sortBags(Bag* bags, int numBags) {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[j].destination < bags[i].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void printSortedBags(Bag* bags, int numBags) {
    printf("Sorted Bags:\n");
    for (int i = 0; i < numBags; i++) {
        printBag(&bags[i]);
    }
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        generateBag(&bags[i]);
    }
    sortBags(bags, NUM_BAGS);
    printSortedBags(bags, NUM_BAGS);
    return 0;
}