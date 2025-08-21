//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 5
#define BAG_SIZE 10
#define BAG_CAPACITY 100

typedef struct {
    int destination;
    int weight;
    int size;
} Bag;

Bag bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];

void generate_bags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; ++i) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % BAG_CAPACITY;
        bags[i].size = rand() % BAG_SIZE;
    }
}

void sort_bags(int (*compar)(const void *, const void *)) {
    qsort(bags, NUM_BAGS, sizeof(Bag), compar);
}

int compare_weight(const void *a, const void *b) {
    return (*(Bag *)a).weight - (*(Bag *)b).weight;
}

int compare_size(const void *a, const void *b) {
    return (*(Bag *)a).size - (*(Bag *)b).size;
}

void print_bags() {
    printf("Bags:\n");
    for (int i = 0; i < NUM_BAGS; ++i) {
        printf("  Bag %d: destination %d, weight %d, size %d\n", i + 1, bags[i].destination, bags[i].weight, bags[i].size);
    }
}

int main() {
    generate_bags();

    printf("Initial bags:\n");
    print_bags();

    sort_bags(compare_weight);
    printf("\nSorted by weight:\n");
    print_bags();

    sort_bags(compare_size);
    printf("\nSorted by size:\n");
    print_bags();

    return 0;
}