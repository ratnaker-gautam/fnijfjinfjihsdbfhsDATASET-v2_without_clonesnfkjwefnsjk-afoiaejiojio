//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 10

typedef struct Bag {
    int carousel;
    int destination;
    int size;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void generate_bags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].size = rand() % BAG_SIZE + 1;
    }
}

void sort_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination == bags[j].destination && bags[i].size > bags[j].size) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: carousel %d, destination %d, size %d\n", i + 1, bags[i].carousel, bags[i].destination, bags[i].size);
    }
}

void move_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == bags[i].destination) {
            continue;
        }

        if (carousels[bags[i].destination] == 0) {
            carousels[bags[i].destination] = bags[i].size;
        } else if (carousels[bags[i].destination] + bags[i].size <= BAG_SIZE) {
            carousels[bags[i].destination] += bags[i].size;
        } else {
            printf("Bag %d cannot be moved to carousel %d.\n", i + 1, bags[i].destination);
            continue;
        }

        carousels[bags[i].carousel] -= bags[i].size;
    }
}

int main() {
    generate_bags();
    sort_bags();
    print_bags();
    move_bags();

    return 0;
}