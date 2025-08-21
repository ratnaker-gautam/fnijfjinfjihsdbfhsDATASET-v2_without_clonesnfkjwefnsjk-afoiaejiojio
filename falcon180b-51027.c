//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 10
#define BAG_SIZE 10

typedef struct {
    int carousel;
    int position;
    int destination;
    int arrived;
    int lost;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = 0;
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].arrived = 0;
        bags[i].lost = 0;
    }
    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = -1;
    }
}

void moveBags() {
    int i, j;
    for (i = 0; i < NUM_CAROUSELS; i++) {
        if (carousels[i] >= 0) {
            for (j = carousels[i]; j < NUM_BAGS; j++) {
                if (bags[j].destination == i) {
                    bags[j].position++;
                    if (bags[j].position == BAG_SIZE) {
                        bags[j].arrived = 1;
                    }
                } else if (bags[j].destination!= -1) {
                    bags[j].position++;
                }
            }
        }
    }
}

void printBags() {
    int i, j;
    for (i = 0; i < NUM_CAROUSELS; i++) {
        if (carousels[i] >= 0) {
            for (j = carousels[i]; j < carousels[i] + BAG_SIZE; j++) {
                if (j < NUM_BAGS) {
                    printf("%d ", bags[j].destination);
                } else {
                    printf("- ");
                }
            }
            printf("\n");
        }
    }
}

int main() {
    int i, choice;
    initialize();
    while (1) {
        system("clear");
        printf("Baggage Handling System\n");
        printf("1. Move bags\n");
        printf("2. Print bags\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                moveBags();
                break;
            case 2:
                printBags();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}