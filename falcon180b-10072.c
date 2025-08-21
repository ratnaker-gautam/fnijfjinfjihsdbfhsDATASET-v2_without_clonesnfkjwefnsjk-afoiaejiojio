//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10
#define CAROUSEL_SIZE 20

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
    int i;

    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Carousel %d, Position %d\n", bags[i].id, bags[i].carousel, bags[i].position);
    }
}

void move_bags(int direction) {
    int i, j;

    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].position + direction >= 0 && bags[i].position + direction < CAROUSEL_SIZE) {
            bags[i].position += direction;
        } else {
            j = bags[i].carousel;

            while (carousels[j] == CAROUSEL_SIZE) {
                j = (j + 1) % NUM_CAROUSELS;
            }

            bags[i].carousel = j;
            bags[i].position = 0;
        }
    }
}

int main() {
    int choice, i;

    initialize();

    do {
        system("clear");
        printf("Airport Baggage Handling Simulation\n");
        print_bags();
        printf("\n");

        printf("1. Move bags clockwise\n");
        printf("2. Move bags counterclockwise\n");
        printf("3. Exit\n");
        printf("\n");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                move_bags(1);
                break;

            case 2:
                move_bags(-1);
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}