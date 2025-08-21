//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

typedef struct {
    int id;
    char destination;
} Bag;

void shuffleArray(Bag arr[], int n) {
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        Bag temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void printArray(Bag arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("ID: %d, Destination: %c\n", arr[i].id, arr[i].destination);
    }
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + (rand() % NUM_DESTINATIONS);
    }

    printf("Initial Baggage Distribution:\n");
    printArray(bags, NUM_BAGS);

    shuffleArray(bags, NUM_BAGS);

    printf("\nShuffled Baggage Distribution:\n");
    printArray(bags, NUM_BAGS);

    Bag sortedBags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        sortedBags[i] = bags[i];
    }

    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        int count = 0;
        for (int j = 0; j < NUM_BAGS; j++) {
            if (sortedBags[j].destination == 'A' + i) {
                count++;
            }
        }
        printf("\nNumber of bags for destination %c: %d\n", 'A' + i, count);
    }

    return 0;
}