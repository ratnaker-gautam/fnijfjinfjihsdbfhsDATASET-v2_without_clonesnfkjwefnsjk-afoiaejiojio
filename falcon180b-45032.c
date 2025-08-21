//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 10
#define NUM_DESTINATIONS 5
#define MAX_BAG_WEIGHT 50
#define MAX_BAG_SIZE 80

struct Bag {
    int weight;
    int size;
    int destination;
};

struct Bag bags[NUM_BAGS];
char destinations[NUM_DESTINATIONS][20];

void generateBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
    }
}

void printBag(struct Bag bag) {
    printf("Weight: %d kg\n", bag.weight);
    printf("Size: %d cm\n", bag.size);
    printf("Destination: %s\n\n", destinations[bag.destination]);
}

int main() {
    srand(time(NULL));
    generateBags();

    int choice;
    while (1) {
        printf("1. Print a random bag\n");
        printf("2. Print all bags\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int bagIndex = rand() % NUM_BAGS;
                printBag(bags[bagIndex]);
                break;
            case 2:
                printf("All bags:\n");
                for (int i = 0; i < NUM_BAGS; i++) {
                    printBag(bags[i]);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}