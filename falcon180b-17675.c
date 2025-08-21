//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_DELAY (rand() % 5) // random delay between 0 and 4 seconds

typedef struct {
    int id;
    int carousel;
    int time_left;
} Bag;

void init_bags(Bag bags[NUM_BAGS]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].time_left = BAG_DELAY;
    }
}

void print_bag(const Bag *bag) {
    printf("Bag %d at carousel %d (%ds left)\n", bag->id, bag->carousel, bag->time_left);
}

void update_bag(Bag *bag) {
    if (bag->time_left > 0) {
        bag->time_left--;
    } else {
        printf("Bag %d has been waiting too long, rerouting to carousel %d\n", bag->id, rand() % NUM_CAROUSELS);
        bag->carousel = rand() % NUM_CAROUSELS;
        bag->time_left = BAG_DELAY;
    }
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    init_bags(bags);

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d placed on carousel %d\n", bags[i].id, bags[i].carousel);
    }

    int num_rerouted = 0;
    while (num_rerouted < NUM_BAGS) {
        usleep(1000000); // simulate 1 second passing

        int num_bags_left = NUM_BAGS;
        while (num_bags_left > 0) {
            Bag *bag = &bags[--num_bags_left];
            update_bag(bag);
            if (bag->time_left == 0) {
                num_rerouted++;
            }
            print_bag(bag);
        }
    }

    return 0;
}