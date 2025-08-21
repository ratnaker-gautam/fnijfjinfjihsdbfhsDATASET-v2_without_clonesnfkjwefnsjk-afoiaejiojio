//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_PASSENGERS 10
#define NUM_CAROUSELS 3
#define BAG_SIZE 5
#define MIN_DELAY 1
#define MAX_DELAY 5

typedef struct {
    int id;
    char *destination;
    int carousel;
    int time_left;
} Bag;

Bag bags[NUM_BAGS];
char *destinations[] = {"New York", "Los Angeles", "Chicago", "Houston", "Philadelphia", "Phoenix", "San Antonio", "San Diego", "Dallas", "San Jose"};

void initialize_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = destinations[rand() % 10];
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].time_left = rand() % (MAX_DELAY - MIN_DELAY + 1) + MIN_DELAY;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d is destined for %s and will arrive at carousel %d in %d minutes.\n", bag.id, bag.destination, bag.carousel, bag.time_left);
}

void handle_bag(Bag bag) {
    printf("Handling bag %d...\n", bag.id);
    bag.time_left--;
    if (bag.time_left == 0) {
        printf("Bag %d has arrived at carousel %d.\n", bag.id, bag.carousel);
    } else {
        printf("Bag %d will arrive at carousel %d in %d minutes.\n", bag.id, bag.carousel, bag.time_left);
    }
}

int main() {
    srand(time(NULL));
    initialize_bags();

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        handle_bag(bags[i]);
        sleep(1);
    }

    return 0;
}