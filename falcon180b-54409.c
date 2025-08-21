//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_ROUNDS 10

struct {
    int destination;
    int status;
} bags[NUM_BAGS];

void init_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].status = 0;
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d -> %d\n", i, bags[i].destination);
    }
}

void sort_bags(int (*compare)(const void *, const void *)) {
    qsort(bags, NUM_BAGS, sizeof(bags[0]), compare);
}

int compare_destinations(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

void round_trip(int round) {
    init_bags();
    print_bags();

    for (int i = 0; i < NUM_ROUNDS; i++) {
        sort_bags(compare_destinations);

        for (int j = 0; j < NUM_BAGS; j++) {
            bags[j].status = 1;
            printf("%d -> %d (Round %d)\n", j, bags[j].destination, round);
        }

        sort_bags(compare_destinations);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        round_trip(i);
        printf("\n");
    }

    return 0;
}