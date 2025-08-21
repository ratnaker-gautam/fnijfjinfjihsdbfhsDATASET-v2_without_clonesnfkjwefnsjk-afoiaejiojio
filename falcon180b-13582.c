//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_SIZE 50
#define MIN_BAG_SIZE 5

typedef struct {
    int id;
    int destination;
    int size;
} Bag;

Bag bags[NUM_BAGS];
int num_bags;

void generate_bags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
        bags[i].size = rand() % MAX_BAG_SIZE + MIN_BAG_SIZE;
    }
    num_bags = NUM_BAGS;
}

void print_bag(Bag bag) {
    printf("Bag %d: Destination %d, Size %d\n", bag.id, bag.destination, bag.size);
}

void sort_bags_by_destination() {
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

void sort_bags_by_size() {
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

int main() {
    generate_bags();
    printf("Unsorted bags:\n");
    for (int i = 0; i < num_bags; i++) {
        print_bag(bags[i]);
    }
    sort_bags_by_destination();
    printf("\nSorted by destination:\n");
    for (int i = 0; i < num_bags; i++) {
        print_bag(bags[i]);
    }
    sort_bags_by_size();
    printf("\nSorted by size:\n");
    for (int i = 0; i < num_bags; i++) {
        print_bag(bags[i]);
    }
    return 0;
}