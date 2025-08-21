//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 5

typedef struct {
    int dest;
    int weight;
} Bag;

Bag bags[NUM_BAGS];

void generate_bags() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].dest = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % 50 + 1;
    }
}

void sort_bags(int (*compare)(const void *, const void *)) {
    qsort(bags, NUM_BAGS, sizeof(Bag), compare);
}

int compare_dest(const void *a, const void *b) {
    return (*(Bag *)a).dest - (*(Bag *)b).dest;
}

int compare_weight(const void *a, const void *b) {
    return (*(Bag *)b).weight - (*(Bag *)a).weight;
}

void print_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Dest %d, Weight %d\n", i + 1, bags[i].dest, bags[i].weight);
    }
}

int main() {
    generate_bags();
    printf("Unsorted Bags:\n");
    print_bags();
    sort_bags(compare_dest);
    printf("\nSorted by Destination:\n");
    print_bags();
    sort_bags(compare_weight);
    printf("\nSorted by Weight:\n");
    print_bags();
    return 0;
}