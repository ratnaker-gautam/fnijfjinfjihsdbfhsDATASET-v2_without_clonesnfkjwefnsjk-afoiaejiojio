//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10
#define MAX_BAGS_PER_CAROUSEL 20

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;

void generateBags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }

    numBags = NUM_BAGS;
}

void printBag(Bag bag) {
    printf("Bag %d is destined for Carousel %d\n", bag.id, bag.destination);
}

void sortBagsByCarousel(int carousel) {
    int startIndex = (carousel - 1) * MAX_BAGS_PER_CAROUSEL;
    int endIndex = startIndex + MAX_BAGS_PER_CAROUSEL - 1;

    for (int i = startIndex; i <= endIndex; i++) {
        if (bags[i].destination == carousel) {
            Bag temp = bags[i];
            bags[i] = bags[startIndex];
            bags[startIndex] = temp;
            startIndex++;
        }
    }
}

int main() {
    generateBags();

    int choice;

    do {
        printf("1. Sort bags by carousel\n");
        printf("2. Print all bags and their destinations\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int carousel;
                printf("Enter the carousel number: ");
                scanf("%d", &carousel);
                sortBagsByCarousel(carousel);
                break;
            case 2:
                for (int i = 0; i < numBags; i++) {
                    printBag(bags[i]);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    } while (1);

    return 0;
}