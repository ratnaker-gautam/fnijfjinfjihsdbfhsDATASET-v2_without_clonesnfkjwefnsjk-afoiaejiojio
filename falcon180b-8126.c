//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 5
#define MAX_BAG_WEIGHT 50

struct Bag {
    int weight;
    char destination[10];
};

void generateBags(struct Bag bags[], int numBags) {
    srand(time(0));
    for (int i = 0; i < numBags; i++) {
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
        strcpy(bags[i].destination, "Destination ");
        bags[i].destination[9] = '0' + i / 10;
    }
}

void sortBags(struct Bag bags[], int numBags) {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].weight > bags[j].weight) {
                struct Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags(struct Bag bags[], int numBags, int numDestinations) {
    int bagsPerDestination = numBags / numDestinations;
    int remainder = numBags % numDestinations;

    for (int i = 0; i < numDestinations; i++) {
        int startIndex = i * bagsPerDestination;
        int endIndex = (i == numDestinations - 1)? numBags - 1 : (i + 1) * bagsPerDestination - 1;

        for (int j = startIndex; j <= endIndex; j++) {
            printf("Bag %d (%d kg) is going to Destination %s\n", j + 1, bags[j].weight, bags[j].destination);
        }
    }
}

int main() {
    struct Bag bags[NUM_BAGS];
    generateBags(bags, NUM_BAGS);
    sortBags(bags, NUM_BAGS);
    distributeBags(bags, NUM_BAGS, NUM_DESTINATIONS);

    return 0;
}