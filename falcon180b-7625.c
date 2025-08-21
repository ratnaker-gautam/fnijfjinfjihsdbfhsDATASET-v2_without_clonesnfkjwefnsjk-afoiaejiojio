//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_PLANES 10

typedef struct {
    int id;
    int destination;
    int status;
} Bag;

typedef struct {
    int id;
    int status;
} Plane;

Bag bags[MAX_BAGS];
Plane planes[MAX_PLANES];

void generateBags() {
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i;
        bags[i].destination = rand() % MAX_PLANES;
        bags[i].status = 0;
    }
}

void generatePlanes() {
    for (int i = 0; i < MAX_PLANES; i++) {
        planes[i].id = i;
        planes[i].status = 0;
    }
}

void sortBags() {
    for (int i = 0; i < MAX_BAGS; i++) {
        for (int j = i + 1; j < MAX_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void printBags() {
    for (int i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d is going to plane %d\n", bags[i].id, bags[i].destination);
    }
}

void printPlanes() {
    for (int i = 0; i < MAX_PLANES; i++) {
        printf("Plane %d status: %d\n", planes[i].id, planes[i].status);
    }
}

int main() {
    srand(time(NULL));

    generateBags();
    generatePlanes();
    sortBags();

    printf("Bags sorted by destination:\n");
    printBags();

    printf("\nInitial plane statuses:\n");
    printPlanes();

    int choice;
    while (1) {
        printf("\nChoose an action:\n1. Sort bags\n2. Print bag destinations\n3. Print plane statuses\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                sortBags();
                printf("\nBags sorted by destination:\n");
                printBags();
                break;
            case 2:
                printf("\nBag destinations:\n");
                printBags();
                break;
            case 3:
                printf("\nPlane statuses:\n");
                printPlanes();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}