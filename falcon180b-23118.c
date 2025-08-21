//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10
#define NUM_DESTINATIONS 5

typedef struct {
    int flight_id;
    int destination_id;
    int status;
} Bag;

Bag bags[NUM_BAGS];

void initialize_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].flight_id = rand() % NUM_FLIGHTS + 1;
        bags[i].destination_id = rand() % NUM_DESTINATIONS + 1;
        bags[i].status = 0;
    }
}

void print_bag(Bag bag) {
    printf("Flight %d -> Destination %d\n", bag.flight_id, bag.destination_id);
}

void sort_bags(Bag bags[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (bags[j].flight_id > bags[j + 1].flight_id) {
                Bag temp = bags[j];
                bags[j] = bags[j + 1];
                bags[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_bags();
    sort_bags(bags, NUM_BAGS);
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }
    return 0;
}