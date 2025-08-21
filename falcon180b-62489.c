//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

// Baggage structure
typedef struct {
    int bagID;
    char destination;
} Baggage;

// Function prototypes
void generateBags(Baggage* bags);
void printBag(Baggage bag);
int getRandomDestination();
void sortBags(Baggage* bags);

int main() {
    Baggage bags[NUM_BAGS];
    generateBags(bags);
    sortBags(bags);
    printf("Sorted bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }
    return 0;
}

void generateBags(Baggage* bags) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].bagID = i + 1;
        bags[i].destination = getRandomDestination();
    }
}

int getRandomDestination() {
    return rand() % NUM_DESTINATIONS + 1;
}

void printBag(Baggage bag) {
    printf("Bag ID: %d, Destination: %c\n", bag.bagID, bag.destination);
}

void sortBags(Baggage* bags) {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                Baggage temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}