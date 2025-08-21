//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10

typedef struct {
    int id;
    int carousel;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].status = 0;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_bags() {
    int i;

    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].status == 1) {
            printf("Bag %d collected from carousel %d\n", bags[i].id, bags[i].carousel);
        } else {
            printf("Bag %d waiting at carousel %d\n", bags[i].id, bags[i].carousel);
        }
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

    carousels[to_carousel]++;
    carousels[from_carousel]--;
}

int main() {
    int i, choice;

    init();

    while (1) {
        printf("1. Move bag\n");
        printf("2. Print bags\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter bag ID: ");
            scanf("%d", &i);
            printf("Enter current carousel: ");
            scanf("%d", &i);
            printf("Enter destination carousel: ");
            scanf("%d", &i);
            move_bag(i, i, i);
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