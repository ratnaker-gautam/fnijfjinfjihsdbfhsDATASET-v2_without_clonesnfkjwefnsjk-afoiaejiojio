//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_DESTINATIONS 10
#define MAX_BAG_SIZE 100

typedef struct {
    int size;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int num_bags = 0;

void generate_bag() {
    int size = rand() % MAX_BAG_SIZE + 1;
    int destination = rand() % NUM_DESTINATIONS;

    bags[num_bags].size = size;
    bags[num_bags].destination = destination;

    num_bags++;
}

void sort_bags() {
    for (int i = 0; i < num_bags - 1; i++) {
        for (int j = i + 1; j < num_bags; j++) {
            if (bags[i].size > bags[j].size) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void print_bags() {
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d: Size %d, Destination %d\n", i + 1, bags[i].size, bags[i].destination);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        generate_bag();
    }

    sort_bags();

    printf("Unsorted Bags:\n");
    print_bags();

    return 0;
}