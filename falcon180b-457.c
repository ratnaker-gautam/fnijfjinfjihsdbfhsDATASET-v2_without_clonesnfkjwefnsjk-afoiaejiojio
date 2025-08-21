//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 10

typedef struct {
    int id;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = -1;
    }
}

void print_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d is on carousel %d\n", bags[i].id, bags[i].carousel);
    }
}

void move_bag(int bag_id, int from_carousel, int to_carousel) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == bag_id) {
            bags[i].carousel = to_carousel;
            break;
        }
    }

    carousels[from_carousel] = -1;
    carousels[to_carousel] = bag_id;
}

int main() {
    int choice, bag_id, from_carousel, to_carousel;

    initialize();
    print_bags();

    while (1) {
        printf("Enter your choice:\n");
        printf("1. Move a bag\n");
        printf("2. Print current status\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter bag ID: ");
                scanf("%d", &bag_id);
                printf("Enter current carousel: ");
                scanf("%d", &from_carousel);
                printf("Enter destination carousel: ");
                scanf("%d", &to_carousel);
                move_bag(bag_id, from_carousel, to_carousel);
                break;
            case 2:
                print_bags();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}