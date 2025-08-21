//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_COLORS 5
#define BAG_SIZES 4
#define BAG_TYPES 3

typedef struct {
    int carousel;
    int position;
    int destination;
    int color;
    int size;
    int type;
} Bag;

void init_bags(Bag bags[NUM_BAGS]) {
    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = rand() % 10;
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].color = rand() % BAG_COLORS;
        bags[i].size = rand() % BAG_SIZES;
        bags[i].type = rand() % BAG_TYPES;
    }
}

void print_bag(Bag bag) {
    printf("Bag #%d: ", bag.color);
    switch (bag.size) {
        case 0:
            printf("Small");
            break;
        case 1:
            printf("Medium");
            break;
        case 2:
            printf("Large");
            break;
        case 3:
            printf("Extra Large");
            break;
    }
    printf(", Type: ");
    switch (bag.type) {
        case 0:
            printf("Soft");
            break;
        case 1:
            printf("Hard");
            break;
        case 2:
            printf("Rolling");
            break;
    }
    printf("\n");
}

void move_bags(Bag bags[NUM_BAGS]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].position == 0) {
            bags[i].position = 10;
            bags[i].carousel = bags[i].destination;
        } else {
            bags[i].position--;
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    init_bags(bags);
    srand(time(NULL));

    int i;
    for (i = 0; i < 10; i++) {
        printf("Round %d:\n", i + 1);
        print_bag(bags[i]);
        move_bags(bags);
    }

    return 0;
}