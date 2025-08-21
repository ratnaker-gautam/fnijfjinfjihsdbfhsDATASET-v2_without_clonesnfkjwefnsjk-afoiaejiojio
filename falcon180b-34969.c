//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_BAGS 500
#define NUM_GATES 5
#define NUM_CAROUSELS 3
#define BAG_SIZE 10

typedef struct {
    int gate;
    int carousel;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;
int currBag = 0;
int currGate = 0;
int currCarousel = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].gate = rand() % NUM_GATES;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].status = 0;
    }
    numBags = 0;
    currBag = 0;
    currGate = 0;
    currCarousel = 0;
}

void addBag() {
    if (numBags >= MAX_BAGS) {
        printf("Sorry, baggage system is full.\n");
        return;
    }
    bags[currBag].status = 1;
    numBags++;
}

void removeBag() {
    if (numBags == 0) {
        printf("Sorry, no bags in the system.\n");
        return;
    }
    bags[currBag].status = 0;
    numBags--;
}

void moveBag(int gate, int carousel) {
    int bagIndex = currBag;
    while (bagIndex!= -1 && bags[bagIndex].status == 0) {
        bagIndex = (bagIndex + 1) % NUM_BAGS;
    }
    if (bagIndex == -1) {
        printf("Sorry, no bags in the system.\n");
        return;
    }
    bags[bagIndex].gate = gate;
    bags[bagIndex].carousel = carousel;
}

void displayBags() {
    printf("Bags in the system:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].status == 1) {
            printf("Bag %d: Gate %d, Carousel %d\n", i, bags[i].gate, bags[i].carousel);
        }
    }
}

int main() {
    init();
    int choice;
    while (1) {
        printf("Airport Baggage Handling Simulation\n");
        printf("1. Add Bag\n");
        printf("2. Remove Bag\n");
        printf("3. Move Bag\n");
        printf("4. Display Bags\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addBag();
                break;
            case 2:
                removeBag();
                break;
            case 3:
                printf("Enter gate number: ");
                int gate;
                scanf("%d", &gate);
                printf("Enter carousel number: ");
                int carousel;
                scanf("%d", &carousel);
                moveBag(gate, carousel);
                break;
            case 4:
                displayBags();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}