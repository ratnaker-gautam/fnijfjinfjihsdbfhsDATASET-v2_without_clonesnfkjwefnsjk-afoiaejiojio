//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_PLANES 10
#define NUM_DESTINATIONS 20
#define NUM_BAGGAGE_CARTS 5

enum {
    BAG_STATE_ARRIVAL = 0,
    BAG_STATE_LOADING,
    BAG_STATE_UNLOADING,
    BAG_STATE_TRANSIT,
    BAG_STATE_LOST
};

typedef struct {
    int id;
    int state;
    int plane;
    int destination;
} Bag;

Bag bags[NUM_BAGS];

void init_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].state = BAG_STATE_ARRIVAL;
        bags[i].plane = -1;
        bags[i].destination = -1;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d: ", bag.id);
    switch (bag.state) {
        case BAG_STATE_ARRIVAL:
            printf("arrived\n");
            break;
        case BAG_STATE_LOADING:
            printf("loading onto plane %d\n", bag.plane);
            break;
        case BAG_STATE_UNLOADING:
            printf("unloading from plane %d\n", bag.plane);
            break;
        case BAG_STATE_TRANSIT:
            printf("in transit to destination %d\n", bag.destination);
            break;
        case BAG_STATE_LOST:
            printf("lost\n");
            break;
    }
}

void simulate_baggage_handling() {
    init_bags();

    int num_lost_bags = 0;

    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        Bag* bag = &bags[i];
        bag->plane = rand() % NUM_PLANES;
        bag->destination = rand() % NUM_DESTINATIONS;

        if (rand() % 10 == 0) {
            // Bag is lost with 10% probability
            bag->state = BAG_STATE_LOST;
            num_lost_bags++;
        } else {
            bag->state = BAG_STATE_ARRIVAL;
        }
    }

    printf("Number of lost bags: %d\n", num_lost_bags);

    for (int i = 0; i < NUM_BAGS; i++) {
        Bag bag = bags[i];
        switch (bag.state) {
            case BAG_STATE_ARRIVAL:
                printf("Bag %d arrived and is waiting for loading\n", bag.id);
                break;
            case BAG_STATE_LOADING:
                printf("Bag %d is loading onto plane %d\n", bag.id, bag.plane);
                break;
            case BAG_STATE_UNLOADING:
                printf("Bag %d is unloading from plane %d\n", bag.id, bag.plane);
                break;
            case BAG_STATE_TRANSIT:
                printf("Bag %d is in transit to destination %d\n", bag.id, bag.destination);
                break;
            case BAG_STATE_LOST:
                printf("Bag %d is lost\n", bag.id);
                break;
        }
    }
}

int main() {
    simulate_baggage_handling();
    return 0;
}