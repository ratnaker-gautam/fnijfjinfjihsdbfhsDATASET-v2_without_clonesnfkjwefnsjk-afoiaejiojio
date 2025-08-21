//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 100
#define CAROUSEL_SIZE 50

typedef struct {
    int id;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].carousel = -1;
    }

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void addBag(int carousel) {
    int bagId = rand() % NUM_BAGS;

    if (carousels[carousel] == CAROUSEL_SIZE) {
        printf("Carousel %d is full. Bag %d cannot be added.\n", carousel, bagId);
        return;
    }

    bags[bagId].carousel = carousel;
    carousels[carousel]++;
}

void removeBag(int carousel, int bagId) {
    int index = -1;

    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == bagId && bags[i].carousel == carousel) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Bag %d is not on carousel %d.\n", bagId, carousel);
        return;
    }

    bags[index].carousel = -1;
    carousels[carousel]--;
}

void printCarousel(int carousel) {
    printf("Carousel %d:\n", carousel);

    int count = 0;
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == carousel) {
            printf("%d ", bags[i].id);
            count++;

            if (count == CAROUSEL_SIZE) {
                break;
            }
        }
    }

    printf("\n");
}

int main() {
    srand(time(NULL));
    init();

    int choice;
    do {
        printf("Airport Baggage Handling Simulation\n");
        printf("1. Add a bag to a carousel\n");
        printf("2. Remove a bag from a carousel\n");
        printf("3. Print the bags on a carousel\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int carousel;
                printf("Enter the carousel number: ");
                scanf("%d", &carousel);
                addBag(carousel);
                break;
            case 2:
                int bagId;
                printf("Enter the bag ID: ");
                scanf("%d", &bagId);
                int carouselToRemoveFrom;
                printf("Enter the carousel number: ");
                scanf("%d", &carouselToRemoveFrom);
                removeBag(carouselToRemoveFrom, bagId);
                break;
            case 3:
                int carouselToPrint;
                printf("Enter the carousel number: ");
                scanf("%d", &carouselToPrint);
                printCarousel(carouselToPrint);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}