//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_TERMINALS 4
#define TERMINAL_CAPACITY 25
#define BAG_DELAY (rand() % 5) // Random delay between 0-4 seconds

typedef struct {
    int terminal;
    int time;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;

void generateBags() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].terminal = rand() % NUM_TERMINALS;
        bags[i].time = rand() % 60 + 1; // Time between 1-60 seconds
        numBags++;
    }
}

void sortBagsByTime(Bag *bagArray, int n) {
    int i, j;
    Bag temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (bagArray[j].time > bagArray[j + 1].time) {
                temp = bagArray[j];
                bagArray[j] = bagArray[j + 1];
                bagArray[j + 1] = temp;
            }
        }
    }
}

void handleBag(int terminal, int time) {
    printf("Bag handled at Terminal %d in %d seconds\n", terminal, time);
}

int main() {
    generateBags();
    sortBagsByTime(bags, numBags);

    int i;
    for (i = 0; i < numBags; i++) {
        int j;
        for (j = 0; j < BAG_DELAY; j++) {
            printf(".");
            fflush(stdout);
            usleep(100000); // Sleep for 0.1 seconds
        }
        handleBag(bags[i].terminal, bags[i].time);
    }

    return 0;
}