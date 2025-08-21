//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 50
#define NUM_DESTINATIONS 10
#define NUM_CAROUSELS 5
#define BAG_SIZE 10

struct Bag {
    int destination;
    int carousel;
    int time_to_destination;
};

void init_bags(struct Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].time_to_destination = rand() % 10 + 1;
    }
}

void print_bags(struct Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d, Carousel %d, Time to Destination %d\n", i, bags[i].destination, bags[i].carousel, bags[i].time_to_destination);
    }
}

void move_bag(struct Bag bags[], int source_carousel, int destination_carousel) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == source_carousel && bags[i].destination == destination_carousel) {
            bags[i].carousel = destination_carousel;
            printf("Bag %d moved from carousel %d to carousel %d\n", i, source_carousel, destination_carousel);
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    struct Bag bags[NUM_BAGS];
    init_bags(bags);
    print_bags(bags);

    int source_carousel, destination_carousel;
    while (1) {
        printf("Enter source carousel number: ");
        scanf("%d", &source_carousel);
        printf("Enter destination carousel number: ");
        scanf("%d", &destination_carousel);

        move_bag(bags, source_carousel, destination_carousel);

        print_bags(bags);
    }

    return 0;
}