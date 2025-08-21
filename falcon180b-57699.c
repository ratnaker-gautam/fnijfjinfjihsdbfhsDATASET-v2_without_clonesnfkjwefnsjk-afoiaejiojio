//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 10

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }
}

void init_carousels() {
    int i;
    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void load_bag(int bag_id, int carousel) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == bag_id) {
            bags[i].carousel = carousel;
            break;
        }
    }
}

void unload_bag(int bag_id) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == bag_id) {
            bags[i].carousel = 0;
            break;
        }
    }
}

void print_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel!= 0) {
            printf("Bag %d on carousel %d\n", bags[i].id, bags[i].carousel);
        }
    }
}

void main() {
    int i;
    srand(time(NULL));
    init_bags();
    init_carousels();

    while (1) {
        printf("Current baggage situation:\n");
        print_bags();

        int choice;
        printf("Enter your choice:\n1. Load bag\n2. Unload bag\n3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter bag ID: ");
            scanf("%d", &i);
            printf("Enter carousel number: ");
            scanf("%d", &choice);
            load_bag(i, choice);
            break;
        case 2:
            printf("Enter bag ID: ");
            scanf("%d", &i);
            unload_bag(i);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }
}