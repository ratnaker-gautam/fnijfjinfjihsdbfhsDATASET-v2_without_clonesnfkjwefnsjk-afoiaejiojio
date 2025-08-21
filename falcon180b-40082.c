//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAGGAGE_CLAIM_TIME 60
#define BAG_DELAY_TIME 5

typedef struct {
    int id;
    int destination;
} Bag;

void generateBags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
    }
}

void printBag(Bag bag) {
    printf("Bag %d is destined for location %d.\n", bag.id, bag.destination);
}

void simulateBaggageHandling(Bag bags[NUM_BAGS]) {
    srand(time(0));
    generateBags(bags);

    int bagsClaimed = 0;
    int bagsDelayed = 0;

    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d has been loaded onto the plane.\n", bags[i].id);
        sleep(BAGGAGE_CLAIM_TIME);

        if (bags[i].destination == rand() % NUM_DESTINATIONS + 1) {
            printf("Bag %d has been claimed.\n", bags[i].id);
            bagsClaimed++;
        } else {
            printf("Bag %d has been delayed.\n", bags[i].id);
            bagsDelayed++;
        }

        sleep(BAG_DELAY_TIME);
    }

    printf("Total bags claimed: %d\n", bagsClaimed);
    printf("Total bags delayed: %d\n", bagsDelayed);
}

int main() {
    Bag bags[NUM_BAGS];
    simulateBaggageHandling(bags);
    return 0;
}