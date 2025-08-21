//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 10

typedef struct {
    int carousel;
    int position;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = 0;
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d is on carousel %d at position %d\n", i, bags[i].carousel, bags[i].position);
    }
}

void move_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].position < BAG_SIZE) {
            bags[i].position++;
        } else {
            bags[i].position = 0;
            bags[i].carousel = rand() % NUM_CAROUSELS;
        }
    }
}

void sort_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].carousel > bags[j].carousel) {
                int temp = bags[i].carousel;
                bags[i].carousel = bags[j].carousel;
                bags[j].carousel = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        printf("Current bag positions:\n");
        print_bags();

        move_bags();

        printf("Sorted bags by carousel number:\n");
        sort_bags();
        print_bags();

        printf("\n");
        fflush(stdout);
        sleep(1);
    }

    return 0;
}