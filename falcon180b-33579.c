//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 3
#define MAX_BAGS_PER_CAROUSEL 30
#define BAG_SIZE 10
#define DELAY_TIME 2

typedef struct {
    int carousel;
    int position;
    int destination;
    int time_left;
} Bag;

void init_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = rand() % MAX_BAGS_PER_CAROUSEL;
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].time_left = DELAY_TIME;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d is on carousel %d at position %d. It is destined for carousel %d and has %d seconds left.\n", bag.destination, bag.carousel, bag.position, bag.destination, bag.time_left);
}

void move_bag(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        if (bags[i].time_left > 0) {
            bags[i].time_left--;
        } else {
            int new_carousel = bags[i].destination;
            int new_position = (bags[i].position + 1) % MAX_BAGS_PER_CAROUSEL;
            if (new_carousel!= bags[i].carousel) {
                printf("Bag %d is moving from carousel %d to carousel %d.\n", bags[i].destination, bags[i].carousel, new_carousel);
            }
            bags[i].carousel = new_carousel;
            bags[i].position = new_position;
            bags[i].time_left = DELAY_TIME;
        }
    }
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    init_bags(bags, NUM_BAGS);

    while (1) {
        system("clear");
        printf("Current status of baggage handling system:\n");
        for (int i = 0; i < NUM_BAGS; i++) {
            print_bag(bags[i]);
        }
        move_bag(bags, NUM_BAGS);
        sleep(1);
    }

    return 0;
}