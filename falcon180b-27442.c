//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define NUM_DESTINATIONS 10

typedef struct {
    int id;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];
int destinations[NUM_DESTINATIONS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
    }
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = rand() % NUM_DESTINATIONS;
    }
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = 0;
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d -> %d\n", bags[i].id, bags[i].destination);
    }
}

void print_carousels() {
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printf("%d\n", carousels[i]);
    }
}

void print_destinations() {
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        printf("%d : %d\n", i + 1, destinations[i]);
    }
}

int main() {
    init();
    int choice;
    while (1) {
        printf("1. Print bags\n");
        printf("2. Print carousels\n");
        printf("3. Print destinations\n");
        printf("4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            print_bags();
            break;
        case 2:
            print_carousels();
            break;
        case 3:
            print_destinations();
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }
    return 0;
}