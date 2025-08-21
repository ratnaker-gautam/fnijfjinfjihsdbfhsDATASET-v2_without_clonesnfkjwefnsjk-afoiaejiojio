//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 50

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].carousel = -1;
    }
}

void printBag(Bag bag) {
    printf("Bag %d is destined for carousel %d and is currently on carousel %d.\n", bag.id, bag.destination, bag.carousel);
}

void moveBag(Bag bags[], int fromCarousel, int toCarousel) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == fromCarousel && bags[i].destination == toCarousel) {
            bags[i].carousel = toCarousel;
            printf("Bag %d has been moved from carousel %d to carousel %d.\n", bags[i].id, fromCarousel, toCarousel);
            return;
        }
    }
    printf("No bag found matching the given criteria.\n");
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);

    int choice;
    do {
        printf("Airport Baggage Handling Simulation\n");
        printf("1. Move a bag\n");
        printf("2. Print status of all bags\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the ID of the bag you want to move: ");
                int bagID;
                scanf("%d", &bagID);
                printf("Enter the carousel number where the bag is currently located: ");
                int fromCarousel;
                scanf("%d", &fromCarousel);
                printf("Enter the carousel number where you want to move the bag: ");
                int toCarousel;
                scanf("%d", &toCarousel);
                moveBag(bags, fromCarousel, toCarousel);
                break;
            case 2:
                printf("Status of all bags:\n");
                for (int i = 0; i < NUM_BAGS; i++) {
                    printBag(bags[i]);
                }
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}