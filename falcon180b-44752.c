//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_PASSENGERS 50
#define MAX_BAGS_PER_PASSENGER 3
#define MAX_BAGS_PER_DESTINATION 10

typedef struct {
    int id;
    int destination;
    int num_bags;
} Passenger;

typedef struct {
    int id;
    int destination;
} Bag;

Passenger passengers[NUM_PASSENGERS];
Bag bags[NUM_BAGS];

void generate_passengers() {
    int i;
    for (i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i].id = i + 1;
        passengers[i].destination = rand() % NUM_DESTINATIONS + 1;
        passengers[i].num_bags = rand() % MAX_BAGS_PER_PASSENGER + 1;
    }
}

void generate_bags() {
    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
    }
}

void print_passengers() {
    int i;
    for (i = 0; i < NUM_PASSENGERS; i++) {
        printf("Passenger %d: Destination %d, Bags: ", passengers[i].id, passengers[i].destination);
        int j;
        for (j = 0; j < passengers[i].num_bags; j++) {
            printf("%d ", bags[i*passengers[i].num_bags+j].id);
        }
        printf("\n");
    }
}

void print_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d\n", bags[i].id, bags[i].destination);
    }
}

int main() {
    srand(time(NULL));

    generate_passengers();
    generate_bags();

    print_passengers();
    print_bags();

    return 0;
}