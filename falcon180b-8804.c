//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 10
#define NUM_ROUNDS 10

typedef struct {
    int id;
    int destination;
    int weight;
    int status;
} Bag;

void initialize_bags(Bag bags[NUM_BAGS]) {
    int i;
    for(i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i+1;
        bags[i].destination = rand() % 10 + 1;
        bags[i].weight = rand() % 100 + 1;
        bags[i].status = 0;
    }
}

void print_bags(Bag bags[NUM_BAGS]) {
    int i;
    for(i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d, Weight %d, Status %d\n", bags[i].id, bags[i].destination, bags[i].weight, bags[i].status);
    }
}

void sort_bags(Bag bags[NUM_BAGS], int (*compare)(const void *, const void *)) {
    qsort(bags, NUM_BAGS, sizeof(Bag), compare);
}

int compare_weight(const void *a, const void *b) {
    Bag *bag1 = (Bag *)a;
    Bag *bag2 = (Bag *)b;
    return bag1->weight - bag2->weight;
}

int main() {
    Bag bags[NUM_BAGS];
    initialize_bags(bags);
    srand(time(NULL));
    int i;
    for(i = 0; i < NUM_ROUNDS; i++) {
        printf("Round %d:\n", i+1);
        print_bags(bags);
        sort_bags(bags, compare_weight);
        printf("\n");
    }
    return 0;
}