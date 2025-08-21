//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10

typedef struct {
    int id;
    int weight;
    int flight;
} Bag;

typedef struct {
    int id;
    int bags_count;
    int bags[MAX_BAGS];
} Flight;

int main() {
    srand(time(NULL));

    Bag bags[MAX_BAGS];
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = rand() % 100;
        bags[i].weight = rand() % 1000;
        bags[i].flight = rand() % MAX_FLIGHTS;
    }

    Flight flights[MAX_FLIGHTS];
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].id = rand() % 100;
        flights[i].bags_count = rand() % 100;
        for (int j = 0; j < flights[i].bags_count; j++) {
            flights[i].bags[j] = rand() % MAX_BAGS;
        }
    }

    for (int i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d - Weight: %d, Flight: %d\n", bags[i].id, bags[i].weight, bags[i].flight);
    }

    for (int i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d - Bags: ", flights[i].id);
        for (int j = 0; j < flights[i].bags_count; j++) {
            printf("Bag %d ", flights[i].bags[j]);
        }
        printf("\n");
    }

    return 0;
}