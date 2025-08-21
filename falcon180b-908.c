//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_BAG_SIZE 100

typedef struct {
    int id;
    int size;
    int destination;
    int status;
} Bag;

void generateBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        bags[i].id = i + 1;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
        bags[i].destination = rand() % 10 + 1;
        bags[i].status = 0;
    }
}

void printBag(Bag bag) {
    printf("ID: %d, Size: %d, Destination: %d, Status: %d\n", bag.id, bag.size, bag.destination, bag.status);
}

void sortBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void loadBags(Bag bags[], int numBags, int capacity) {
    int numLoadedBags = 0;
    for (int i = 0; i < numBags; i++) {
        if (bags[i].size <= capacity) {
            bags[i].status = 1;
            numLoadedBags++;
        }
    }
    printf("Loaded %d bags out of %d\n", numLoadedBags, numBags);
}

void unloadBags(Bag bags[], int numBags, int capacity) {
    int numUnloadedBags = 0;
    for (int i = 0; i < numBags; i++) {
        if (bags[i].status == 1 && bags[i].size <= capacity) {
            bags[i].status = 0;
            numUnloadedBags++;
        }
    }
    printf("Unloaded %d bags out of %d\n", numUnloadedBags, numBags);
}

int main() {
    srand(time(NULL));

    Bag bags[MAX_BAGS];
    int numBags = 50;
    generateBags(bags, numBags);

    for (int i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }

    sortBags(bags, numBags);

    for (int i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }

    int capacity = 500;
    loadBags(bags, numBags, capacity);

    unloadBags(bags, numBags, capacity);

    return 0;
}