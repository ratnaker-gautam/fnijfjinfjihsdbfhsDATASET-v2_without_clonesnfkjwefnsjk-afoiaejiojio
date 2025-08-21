//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_PLANES 10
#define NUM_DESTINATIONS 20

typedef struct {
    int id;
    char origin;
    char destination;
} Baggage;

Baggage bags[NUM_BAGS];

void generateBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].origin = 'A' + (i % 26);
        bags[i].destination = 'A' + ((i + 1) % 26);
    }
}

void printBag(Baggage bag) {
    printf("Baggage %d from %c to %c\n", bag.id, bag.origin, bag.destination);
}

void sortBags(Baggage bags[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (bags[i].destination > bags[j].destination) {
                Baggage temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    generateBags();
    printf("Unsorted baggage:\n");
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }
    sortBags(bags, NUM_BAGS);
    printf("\nSorted baggage:\n");
    for (i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }
    return 0;
}