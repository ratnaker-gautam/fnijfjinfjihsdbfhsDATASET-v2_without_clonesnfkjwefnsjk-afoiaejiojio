//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10

typedef struct {
    int id;
    int carousel;
    int status;
} Bag;

Bag bags[NUM_BAGS];

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].status = 0;
    }
}

void printBag(Bag b) {
    printf("Bag %d: ", b.id);
    if (b.status == 0) {
        printf("on carousel %d\n", b.carousel);
    } else {
        printf("claimed\n");
    }
}

void claimBag(int id) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == id && bags[i].status == 0) {
            bags[i].status = 1;
            printf("Bag %d claimed by passenger\n", id);
            return;
        }
    }
    printf("Bag %d not found\n", id);
}

void main() {
    generateBags();

    int choice;
    while (1) {
        printf("Airport Baggage Handling Simulation\n");
        printf("1. Generate bags\n");
        printf("2. Claim bag\n");
        printf("3. Print status of all bags\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                generateBags();
                break;
            case 2:
                printf("Enter bag ID: ");
                int id;
                scanf("%d", &id);
                claimBag(id);
                break;
            case 3:
                printf("Status of all bags:\n");
                for (int i = 0; i < NUM_BAGS; i++) {
                    printBag(bags[i]);
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
}