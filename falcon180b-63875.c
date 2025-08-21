//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 5

typedef struct {
    int id;
    int destination;
} Bag;

Bag bags[NUM_BAGS];

void generateBags() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
    }
}

void printBag(Bag bag) {
    printf("Bag %d is destined for location %d\n", bag.id, bag.destination);
}

void sortBags(Bag arr[], int n) {
    int i, j;
    Bag temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].destination > arr[j + 1].destination) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    int i;
    generateBags();
    printf("Unsorted bags:\n");
    for (i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }
    sortBags(bags, NUM_BAGS);
    printf("\nSorted bags:\n");
    for (i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }
    return 0;
}