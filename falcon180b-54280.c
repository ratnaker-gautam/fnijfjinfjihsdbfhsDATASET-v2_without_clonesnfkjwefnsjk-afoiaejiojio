//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 50

typedef struct {
    int id;
    char destination[20];
    int carousel;
} Bag;

void generate_bags(Bag bags[NUM_BAGS]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "City %d", rand() % 100);
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void print_bag(const Bag *bag) {
    printf("Bag %d: Destination - %s, Carousel - %d\n", bag->id, bag->destination, bag->carousel);
}

void sort_bags_by_carousel(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].carousel > bags[j].carousel) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generate_bags(bags);

    printf("Unsorted Bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(&bags[i]);
    }

    sort_bags_by_carousel(bags);

    printf("\nBags sorted by carousel:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(&bags[i]);
    }

    return 0;
}