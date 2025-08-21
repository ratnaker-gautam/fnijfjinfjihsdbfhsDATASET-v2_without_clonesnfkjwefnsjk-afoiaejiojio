//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 3

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init_bags() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d is going to carousel %d\n", bag.id, bag.destination);
}

void sort_bags(Bag bags[], int n) {
    int i, j;
    Bag temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (bags[j].destination > bags[j + 1].destination) {
                temp = bags[j];
                bags[j] = bags[j + 1];
                bags[j + 1] = temp;
            }
        }
    }
}

void distribute_bags(Bag bags[], int n, int carousels[]) {
    int i;
    for (i = 0; i < n; i++) {
        carousels[bags[i].destination - 1]++;
    }
}

int main() {
    int i;
    init_bags();
    printf("Initial distribution of bags:\n");
    for (i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d has %d bags\n", i + 1, carousels[i]);
    }
    sort_bags(bags, NUM_BAGS);
    printf("\nBags sorted by destination carousel:\n");
    for (i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }
    distribute_bags(bags, NUM_BAGS, carousels);
    printf("\nFinal distribution of bags:\n");
    for (i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d has %d bags\n", i + 1, carousels[i]);
    }
    return 0;
}