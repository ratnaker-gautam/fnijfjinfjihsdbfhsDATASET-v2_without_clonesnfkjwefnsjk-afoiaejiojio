//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_SIZE 10
#define NUM_CAROUSELS 4
#define BAG_DELIVERY_TIME 5
#define BAG_RETRIEVAL_TIME 10

typedef struct {
    int id;
    int carousel;
    int time_left;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].time_left = BAG_DELIVERY_TIME;
    }
}

void print_bag_info(Bag bag) {
    printf("Bag %d is on carousel %d and will be delivered in %d seconds.\n", bag.id, bag.carousel, bag.time_left);
}

void deliver_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].time_left--;
        if (bags[i].time_left == 0) {
            printf("Bag %d has been delivered to carousel %d.\n", bags[i].id, bags[i].carousel);
            carousels[bags[i].carousel]++;
        }
    }
}

void retrieve_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].time_left == BAG_RETRIEVAL_TIME) {
            printf("Bag %d has been retrieved from carousel %d.\n", bags[i].id, bags[i].carousel);
            carousels[bags[i].carousel]--;
        }
    }
}

int main() {
    init();

    int num_delivered = 0;
    int num_retrieved = 0;

    while (num_delivered < NUM_BAGS || num_retrieved < NUM_BAGS) {
        deliver_bags();
        retrieve_bags();

        printf("Number of bags delivered: %d\n", num_delivered);
        printf("Number of bags retrieved: %d\n", num_retrieved);
        printf("\n");
    }

    return 0;
}