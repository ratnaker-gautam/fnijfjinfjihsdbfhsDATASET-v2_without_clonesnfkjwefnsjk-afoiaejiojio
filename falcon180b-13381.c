//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_WAIT_TIME 10 // In seconds

typedef struct {
    int bagId;
    int arrivalTime;
    int waitTime;
} Bag;

void generateBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].bagId = i + 1;
        bags[i].arrivalTime = rand() % MAX_WAIT_TIME + 1;
        bags[i].waitTime = 0;
    }
}

void printBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d: Arrival Time - %d, Wait Time - %d\n", bags[i].bagId, bags[i].arrivalTime, bags[i].waitTime);
    }
}

void sortBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].arrivalTime > bags[j].arrivalTime) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void handleBags(Bag bags[]) {
    int currentTime = 0;
    while (currentTime < MAX_WAIT_TIME) {
        printf("\nCurrent Time: %d\n", currentTime);
        printBags(bags);
        sortBags(bags);
        for (int i = 0; i < NUM_BAGS; i++) {
            if (bags[i].arrivalTime == currentTime && bags[i].waitTime == 0) {
                bags[i].waitTime = currentTime;
            } else if (bags[i].waitTime > 0 && bags[i].waitTime < MAX_WAIT_TIME) {
                bags[i].waitTime++;
            }
        }
        currentTime++;
        sleep(1);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    handleBags(bags);
    return 0;
}