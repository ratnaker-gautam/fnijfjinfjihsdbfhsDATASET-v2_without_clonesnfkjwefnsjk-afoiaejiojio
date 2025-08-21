//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CONVEYOR_LANES 5
#define MAX_BAG_WEIGHT 50

typedef struct {
    int id;
    int weight;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int num_bags = 0;

void generate_bag() {
    bags[num_bags].id = rand() % NUM_BAGS;
    bags[num_bags].weight = rand() % MAX_BAG_WEIGHT + 1;
    bags[num_bags].destination = rand() % NUM_CONVEYOR_LANES;
    num_bags++;
}

void print_bag(Bag bag) {
    printf("Bag %d weighs %d kg and is destined for conveyor lane %d.\n", bag.id, bag.weight, bag.destination);
}

void sort_bags() {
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

void distribute_bags() {
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d is placed on conveyor lane %d.\n", bags[i].id, bags[i].destination);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        generate_bag();
    }

    sort_bags();

    distribute_bags();

    return 0;
}