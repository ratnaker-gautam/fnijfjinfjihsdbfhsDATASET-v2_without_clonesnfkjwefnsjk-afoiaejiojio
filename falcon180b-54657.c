//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

typedef struct {
    int id;
    char destination;
} Bag;

Bag bags[NUM_BAGS];
char destinations[NUM_DESTINATIONS];

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = rand() % NUM_BAGS;
        bags[i].destination = 'A' + rand() % NUM_DESTINATIONS;
    }
}

void printBag(Bag bag) {
    printf("Bag %d is going to %c\n", bag.id, bag.destination);
}

void sortBags() {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = 0; j < NUM_BAGS - i - 1; j++) {
            if (bags[j].destination > bags[j + 1].destination) {
                Bag temp = bags[j];
                bags[j] = bags[j + 1];
                bags[j + 1] = temp;
            }
        }
    }
}

void distributeBags() {
    int bagsPerDestination[NUM_DESTINATIONS] = {0};

    for (int i = 0; i < NUM_BAGS; i++) {
        bagsPerDestination[bags[i].destination - 'A']++;
    }

    printf("Number of bags per destination:\n");
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        printf("%c: %d\n", 'A' + i, bagsPerDestination[i]);
    }
}

int main() {
    generateBags();
    sortBags();
    distributeBags();

    return 0;
}