//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_SIZE 50
#define BAG_WAIT_TIME 5

typedef struct {
    int id;
    int size;
    int wait_time;
} Bag;

Bag bags[NUM_BAGS];

void initialize_bags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].size = rand() % BAG_SIZE + 1;
        bags[i].wait_time = BAG_WAIT_TIME;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d: Size %d, Wait Time %d\n", bag.id, bag.size, bag.wait_time);
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }
}

void sort_bags_by_size() {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].size > bags[j].size) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    initialize_bags();
    print_bags();
    sort_bags_by_size();
    print_bags();

    return 0;
}