//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_BAG_WEIGHT 50
#define MAX_BAG_SIZE 100
#define BAG_WEIGHT_RANGE (1, 50)
#define BAG_SIZE_RANGE (1, 100)
#define MAX_BAG_WAIT_TIME 5

typedef struct {
    int weight;
    int size;
} Bag;

void generateBag(Bag *bag) {
    bag->weight = rand() % MAX_BAG_WEIGHT + 1;
    bag->size = rand() % MAX_BAG_SIZE + 1;
}

void printBag(Bag bag) {
    printf("Weight: %d kg, Size: %d cm\n", bag.weight, bag.size);
}

void wait(int seconds) {
    printf("Waiting for %d seconds...\n", seconds);
    fflush(stdout);
    sleep(seconds);
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        generateBag(&bags[i]);
    }

    printf("Welcome to the Airport Baggage Handling Simulation!\n");
    printf("There are %d bags to be processed.\n", NUM_BAGS);

    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
        wait(rand() % MAX_BAG_WAIT_TIME + 1);
        printf("Bag %d has been processed.\n", i+1);
    }

    printf("All bags have been processed. Thank you for using our service!\n");

    return 0;
}