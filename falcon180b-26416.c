//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define NUM_DESTINATIONS 10

typedef struct {
    int id;
    char destination;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];
int num_bags_per_carousel[NUM_CAROUSELS];

void initialize(void) {
    int i, j;

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + (rand() % 10);
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = i;
        num_bags_per_carousel[i] = 0;
    }
}

void print_bag_info(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Destination: %c\n", bag.destination);
}

void sort_bags_by_destination(int carousel_index) {
    int i, j;

    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == carousels[carousel_index]) {
            for (j = i - 1; j >= 0 && bags[j].destination == carousels[carousel_index]; j--) {
                Bag temp = bags[j];
                bags[j] = bags[i];
                bags[i] = temp;
            }
            break;
        }
    }
}

void distribute_bags(int carousel_index) {
    int i;

    for (i = 0; i < num_bags_per_carousel[carousel_index]; i++) {
        print_bag_info(bags[i]);
        printf("Bag %d transferred to conveyor belt for destination %c.\n", bags[i].id, bags[i].destination);
    }
}

int main(void) {
    int i, j;

    srand(time(NULL));
    initialize();

    for (i = 0; i < NUM_CAROUSELS; i++) {
        sort_bags_by_destination(i);
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        distribute_bags(i);
    }

    return 0;
}