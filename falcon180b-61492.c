//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define MAX_WAIT_TIME 10

typedef struct {
    int id;
    int weight;
    int status;
} Bag;

void init_bags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % 100 + 1;
        bags[i].status = 0;
    }
}

void print_bag_status(Bag bag) {
    if (bag.status == 0) {
        printf("%d: Waiting\n", bag.id);
    } else if (bag.status == 1) {
        printf("%d: Being loaded\n", bag.id);
    } else if (bag.status == 2) {
        printf("%d: Loaded\n", bag.id);
    }
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    init_bags(bags);

    int loaded_bags = 0;
    int waiting_bags = NUM_BAGS;

    while (waiting_bags > 0) {
        int random_bag_id = rand() % NUM_BAGS;
        Bag bag = bags[random_bag_id];

        if (bag.status == 0) {
            if (bag.weight <= 50) {
                bag.status = 1;
                loaded_bags++;
                printf("%d: Loading...\n", bag.id);
            } else {
                printf("%d: Too heavy, waiting for another plane.\n", bag.id);
            }
        }
    }

    printf("Total loaded bags: %d\n", loaded_bags);

    return 0;
}