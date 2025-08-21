//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_WEIGHT 50
#define MAX_SIZE 100
#define LOST_BAG_RATE 0.01
#define DAMAGED_BAG_RATE 0.02
#define DELAYED_BAG_RATE 0.05

typedef struct {
    int weight;
    int size;
    int lost;
    int damaged;
    int delayed;
} Bag;

void generateBaggage(Bag *bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % MAX_WEIGHT + 1;
        bags[i].size = rand() % MAX_SIZE + 1;
        bags[i].lost = rand() % 100 < LOST_BAG_RATE? 1 : 0;
        bags[i].damaged = rand() % 100 < DAMAGED_BAG_RATE? 1 : 0;
        bags[i].delayed = rand() % 100 < DELAYED_BAG_RATE? 1 : 0;
    }
}

void printBaggage(Bag *bags) {
    printf("Baggage Summary:\n");
    printf("=================\n");
    printf("Total Bags: %d\n", NUM_BAGS);
    printf("Lost Bags: %d\n", countLostBags(bags));
    printf("Damaged Bags: %d\n", countDamagedBags(bags));
    printf("Delayed Bags: %d\n", countDelayedBags(bags));
}

int countLostBags(Bag *bags) {
    int count = 0;
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].lost == 1) {
            count++;
        }
    }
    return count;
}

int countDamagedBags(Bag *bags) {
    int count = 0;
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].damaged == 1) {
            count++;
        }
    }
    return count;
}

int countDelayedBags(Bag *bags) {
    int count = 0;
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].delayed == 1) {
            count++;
        }
    }
    return count;
}

int main() {
    srand(time(NULL));
    Bag baggage[NUM_BAGS];
    generateBaggage(baggage);
    printBaggage(baggage);
    return 0;
}