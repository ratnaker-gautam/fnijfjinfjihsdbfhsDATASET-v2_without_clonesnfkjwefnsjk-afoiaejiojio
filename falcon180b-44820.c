//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_WAIT_TIME 10

typedef struct {
    int id;
    char destination[20];
    int waitTime;
    int status;
} Bag;

void initializeBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination[0] = '\0';
        bags[i].waitTime = rand() % MAX_WAIT_TIME + 1;
        bags[i].status = 0;
    }
}

void printBagInfo(Bag bag) {
    printf("ID: %d\n", bag.id);
    printf("Destination: %s\n", bag.destination);
    printf("Wait Time: %d\n", bag.waitTime);
    printf("Status: %d (0 = waiting, 1 = claimed, 2 = delayed)\n\n");
}

int main() {
    Bag bags[NUM_BAGS];
    initializeBags(bags);

    int numClaimedBags = 0;
    int numDelayedBags = 0;

    while (numClaimedBags < NUM_BAGS) {
        // Simulate baggage handling
        for (int i = 0; i < NUM_BAGS; i++) {
            if (bags[i].status == 0) {
                // Bag is waiting
                bags[i].waitTime--;
                if (bags[i].waitTime == 0) {
                    // Bag has been waiting too long, mark as delayed
                    bags[i].status = 2;
                    numDelayedBags++;
                }
            } else if (bags[i].status == 1) {
                // Bag has been claimed
                bags[i].status = 0;
                bags[i].destination[0] = '\0';
                numClaimedBags++;
            }
        }

        // Print current status of all bags
        printf("Current Status:\n");
        for (int i = 0; i < NUM_BAGS; i++) {
            printBagInfo(bags[i]);
        }
        printf("\n");

        // Delay simulation for one second
        sleep(1);
    }

    printf("All bags have been claimed.\n");
    return 0;
}