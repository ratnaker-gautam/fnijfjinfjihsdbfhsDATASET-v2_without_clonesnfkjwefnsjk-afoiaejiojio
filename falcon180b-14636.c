//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10

typedef struct {
    int id;
    int carousel;
    int position;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = 0;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_bags() {
    int i, j;

    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: ", bags[i].id);
        for (j = 0; j < NUM_CAROUSELS; j++) {
            if (bags[i].carousel == j) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_bags() {
    int i, j;

    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].position < BAG_SIZE - 1) {
            bags[i].position++;
        } else {
            bags[i].position = 0;
            bags[i].carousel = rand() % NUM_CAROUSELS;
        }

        carousels[bags[i].carousel]++;
    }
}

int main() {
    int choice, i;

    initialize();

    while (1) {
        system("clear");
        print_bags();

        printf("\n");
        printf("1. Move bags\n");
        printf("2. Print bags\n");
        printf("3. Exit\n");
        printf("\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            move_bags();
            break;

        case 2:
            print_bags();
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}