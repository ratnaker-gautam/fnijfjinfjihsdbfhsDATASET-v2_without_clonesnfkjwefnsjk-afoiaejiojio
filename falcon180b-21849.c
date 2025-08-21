//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000

typedef struct {
    int id;
    char destination;
    int weight;
} Bag;

Bag bags[MAX_BAGS];

void generateBags() {
    int i;
    srand(time(NULL));

    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % 26 + 'A';
        bags[i].weight = rand() % 100 + 1;
    }
}

void printBag(Bag bag) {
    printf("ID: %d\n", bag.id);
    printf("Destination: %c\n", bag.destination);
    printf("Weight: %d kg\n", bag.weight);
}

int main() {
    generateBags();

    int choice;
    while (1) {
        printf("Airport Baggage Handling Simulation\n");
        printf("1. Print a random bag\n");
        printf("2. Sort bags by destination\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int bagIndex = rand() % MAX_BAGS;
                printBag(bags[bagIndex]);
                break;
            case 2:
                for (int i = 0; i < MAX_BAGS - 1; i++) {
                    for (int j = i + 1; j < MAX_BAGS; j++) {
                        if (bags[i].destination > bags[j].destination) {
                            Bag temp = bags[i];
                            bags[i] = bags[j];
                            bags[j] = temp;
                        }
                    }
                }
                printf("Bags sorted by destination.\n");
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}