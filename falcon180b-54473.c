//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_CAROUSELS 5
#define MAX_BAGS_PER_CAROUSEL 20

typedef struct {
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;

void generateBags() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void displayBags() {
    int i;
    for (i = 0; i < numBags; i++) {
        printf("Bag %d: Destination %d, Carousel %d\n", i+1, bags[i].destination, bags[i].carousel);
    }
}

int main() {
    int choice, destination, carousel;

    generateBags();
    printf("Welcome to the Airport Baggage Handling Simulation!\n");
    displayBags();

    while(1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Add a bag\n2. Remove a bag\n3. Display bags\n4. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter destination (1-%d): ", NUM_DESTINATIONS-1);
                scanf("%d", &destination);
                printf("Enter carousel (1-%d): ", NUM_CAROUSELS-1);
                scanf("%d", &carousel);
                if (numBags >= MAX_BAGS_PER_CAROUSEL) {
                    printf("Sorry, carousel %d is full.\n", carousel);
                } else {
                    bags[numBags].destination = destination;
                    bags[numBags].carousel = carousel;
                    numBags++;
                    printf("Bag added successfully.\n");
                }
                break;
            case 2:
                printf("Enter bag number to remove: ");
                scanf("%d", &destination);
                for (int i = 0; i < numBags; i++) {
                    if (bags[i].destination == destination) {
                        printf("Bag removed successfully.\n");
                        numBags--;
                        break;
                    }
                }
                break;
            case 3:
                displayBags();
                break;
            case 4:
                printf("Thank you for using the Airport Baggage Handling Simulation!\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}