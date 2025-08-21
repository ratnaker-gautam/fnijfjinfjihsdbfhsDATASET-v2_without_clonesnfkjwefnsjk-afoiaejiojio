//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

typedef struct {
    int destination;
    int status;
} Bag;

Bag bags[NUM_BAGS];

void initializeBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].status = 0;
    }
}

void printBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d is destined for location %d and has a status of %d.\n", i, bags[i].destination, bags[i].status);
    }
}

int main() {
    srand(time(NULL));
    initializeBags();
    printBags();

    int choice;
    while (1) {
        printf("Enter your choice:\n");
        printf("1. Print bags\n");
        printf("2. Move a bag to a different destination\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printBags();
                break;
            case 2:
                int bagIndex, newDest;
                printf("Enter the index of the bag to move: ");
                scanf("%d", &bagIndex);
                printf("Enter the new destination for the bag: ");
                scanf("%d", &newDest);
                bags[bagIndex].destination = newDest;
                printf("Bag %d has been moved to destination %d.\n", bagIndex, newDest);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}