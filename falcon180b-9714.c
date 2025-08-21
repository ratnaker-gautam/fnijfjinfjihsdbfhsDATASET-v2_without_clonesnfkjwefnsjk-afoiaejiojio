//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_DELAY (rand() % 10) + 1

typedef struct {
    int destination;
    int flight_number;
    int bag_number;
} Bag;

void generate_bags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].flight_number = rand() % 100;
        bags[i].bag_number = i + 1;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d, Flight %d, Destination %d\n", bag.bag_number, bag.flight_number, bag.destination);
}

void sort_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags - 1; i++) {
        for (int j = i + 1; j < num_bags; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    generate_bags(bags);
    printf("Unsorted bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }

    sort_bags(bags, NUM_BAGS);
    printf("\nSorted bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }

    return 0;
}