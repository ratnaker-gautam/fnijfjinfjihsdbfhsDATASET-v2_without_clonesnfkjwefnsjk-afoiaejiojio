//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 50

typedef struct {
    int id;
    int carousel;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % NUM_CAROUSELS;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = -1;
    }
}

void print_bags() {
    int i;

    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Carousel %d -> %d\n", bags[i].id, bags[i].carousel, bags[i].destination);
    }
}

void move_bag(int bag_id, int from_carousel, int to_carousel) {
    int i;

    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == bag_id && bags[i].carousel == from_carousel) {
            bags[i].carousel = to_carousel;
            break;
        }
    }
}

int main() {
    int choice, bag_id, from_carousel, to_carousel;

    initialize();

    while (1) {
        printf("1. Print bags\n");
        printf("2. Move bag\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            print_bags();
            break;

        case 2:
            printf("Enter bag ID: ");
            scanf("%d", &bag_id);

            printf("Enter current carousel: ");
            scanf("%d", &from_carousel);

            printf("Enter destination carousel: ");
            scanf("%d", &to_carousel);

            move_bag(bag_id, from_carousel, to_carousel);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}