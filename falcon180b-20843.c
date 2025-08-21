//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 50
#define CAROUSEL_SIZE 500

typedef struct {
    int id;
    char destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
char carousels[NUM_CAROUSELS][CAROUSEL_SIZE];
int num_bags_per_carousel[NUM_CAROUSELS];
int current_bag_index = 0;

void generate_bags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + rand() % 26;
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void distribute_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel = bags[i].carousel;
        int index = num_bags_per_carousel[carousel]++;

        carousels[carousel][index] = bags[i].destination;
        printf("Bag %d with destination %c placed on carousel %d at index %d\n", bags[i].id, bags[i].destination, carousel, index);
    }
}

void retrieve_bag(int carousel, char destination) {
    for (int i = 0; i < num_bags_per_carousel[carousel]; i++) {
        if (carousels[carousel][i] == destination) {
            printf("Bag with destination %c retrieved from carousel %d at index %d\n", destination, carousel, i);
            return;
        }
    }

    printf("Bag with destination %c not found on carousel %d\n", destination, carousel);
}

int main() {
    generate_bags();
    distribute_bags();

    int choice;
    while (1) {
        printf("\n");
        printf("1. Retrieve bag\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int carousel;
            char destination;

            printf("Enter carousel number: ");
            scanf("%d", &carousel);

            printf("Enter destination letter: ");
            scanf(" %c", &destination);

            retrieve_bag(carousel, destination);
        } else if (choice == 2) {
            break;
        } else {
            printf("Invalid choice\n");
        }
    }

    return 0;
}