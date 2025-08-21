//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAGS_PER_DEST 10

typedef struct {
    int id;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int num_bags = 0;
int num_destinations = NUM_DESTINATIONS;
int num_bags_per_dest[NUM_DESTINATIONS] = {0};

void generate_bags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % num_destinations;
        num_bags_per_dest[bags[i].destination]++;
        num_bags++;
    }
}

void sort_bags_by_destination() {
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        for (int j = 0; j < num_bags_per_dest[i]; j++) {
            Bag temp = bags[i * MAX_BAGS_PER_DEST + j];
            bags[i * MAX_BAGS_PER_DEST + j] = bags[num_bags - 1];
            bags[num_bags - 1] = temp;
            num_bags--;
        }
    }
}

void print_bags_by_destination() {
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        printf("Bags for destination %d:\n", i + 1);
        for (int j = 0; j < num_bags_per_dest[i]; j++) {
            printf("Bag %d\n", bags[i * MAX_BAGS_PER_DEST + j].id);
        }
    }
}

int main() {
    generate_bags();
    sort_bags_by_destination();
    print_bags_by_destination();

    return 0;
}