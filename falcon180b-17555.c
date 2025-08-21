//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: ID = %d, Destination = %d\n", i + 1, bags[i].id, bags[i].destination);
    }
}

void print_carousels() {
    int i;
    for (i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d: Bags = %d\n", i + 1, carousels[i]);
    }
}

void sort_bags() {
    int i, j, temp;
    for (i = 0; i < NUM_BAGS - 1; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                temp = bags[i].id;
                bags[i].id = bags[j].id;
                bags[j].id = temp;
            }
        }
    }
}

void distribute_bags() {
    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        carousels[bags[i].destination - 1]++;
    }
}

int main() {
    int choice;

    init();

    while (1) {
        printf("1. Print Bags\n");
        printf("2. Print Carousels\n");
        printf("3. Sort Bags\n");
        printf("4. Distribute Bags\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                print_bags();
                break;
            case 2:
                print_carousels();
                break;
            case 3:
                sort_bags();
                break;
            case 4:
                distribute_bags();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}