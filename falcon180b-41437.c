//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define DELAY 2000 // in milliseconds

typedef struct {
    int id;
    int destination_carousel;
    int status;
} Bag;

void initialize_bags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination_carousel = rand() % NUM_CAROUSELS;
        bags[i].status = 0;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d is destined for carousel %d with status %d\n", bag.id, bag.destination_carousel, bag.status);
}

void move_bag(Bag bags[], int from_carousel, int to_carousel) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination_carousel == from_carousel && bags[i].status == 0) {
            bags[i].status = 1;
            printf("Bag %d is being moved from carousel %d to carousel %d\n", bags[i].id, from_carousel, to_carousel);
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    initialize_bags(bags);

    while (1) {
        for (int i = 0; i < NUM_BAGS; i++) {
            if (bags[i].status == 0) {
                int from_carousel = bags[i].destination_carousel;
                int to_carousel = rand() % NUM_CAROUSELS;
                move_bag(bags, from_carousel, to_carousel);
            }
        }
        sleep(DELAY);
    }

    return 0;
}