//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 30

typedef struct {
    int id;
    int carousel;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % 10;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d: Carousel %d -> Destination %d\n", bag.id, bag.carousel, bag.destination);
}

void sort_bags_by_carousel(int carousel) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == carousel) {
            print_bag(bags[i]);
        }
    }
}

void sort_bags_by_destination(int destination) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == destination) {
            print_bag(bags[i]);
        }
    }
}

int main() {
    initialize();
    int choice;

    do {
        printf("Airport Baggage Handling Simulation\n");
        printf("1. Sort bags by carousel\n");
        printf("2. Sort bags by destination\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter carousel number: ");
                scanf("%d", &carousels[0]);
                sort_bags_by_carousel(carousels[0]);
                break;
            case 2:
                printf("Enter destination: ");
                scanf("%d", &carousels[0]);
                sort_bags_by_destination(carousels[0]);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}